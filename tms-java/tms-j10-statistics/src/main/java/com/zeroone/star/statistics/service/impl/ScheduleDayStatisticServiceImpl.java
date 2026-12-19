package com.zeroone.star.statistics.service.impl;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j10.sale.EmployeeDTO;
import com.zeroone.star.project.dto.j10.sale.DepartmentManagerDTO;
import com.zeroone.star.project.dto.j10.statistics.EmployeeScheduleOrderDTO;
import com.zeroone.star.project.dto.j10.statistics.EmployeeScheduleWaybillDTO;
import com.zeroone.star.project.dto.j10.statistics.WaybillCostDTO;
import com.zeroone.star.project.query.j10.statistics.ScheduleDayStatisticQuery;
import com.zeroone.star.project.vo.j10.statistics.ScheduleDayStatisticVO;
import com.zeroone.star.project.vo.j10.statistics.ScheduleDayStatisticExportVO;
import com.zeroone.star.statistics.constant.CostItemCategoryEnum;
import com.zeroone.star.statistics.mapper.ScheduleDayStatisticMapper;
import com.zeroone.star.statistics.service.operation.ScheduleDayStatisticService;
import org.apache.fesod.sheet.FesodSheet;
import org.springframework.beans.BeanUtils;
import org.springframework.http.ContentDisposition;
import org.springframework.http.HttpHeaders;
import org.springframework.http.HttpStatus;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.stereotype.Service;
import org.springframework.web.server.ResponseStatusException;
import java.io.ByteArrayOutputStream;
import java.math.BigDecimal;
import java.math.RoundingMode;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;

/**
 * 运营日报：定人铺底表 -> 批量查订单/运单/费用算账 -> 按部门插合计行。
 *
 * @author RecursiveEcho
 */
@Service
public class ScheduleDayStatisticServiceImpl implements ScheduleDayStatisticService {
  private final ScheduleDayStatisticMapper mapper;

  public ScheduleDayStatisticServiceImpl(ScheduleDayStatisticMapper mapper) {
    this.mapper = mapper;
  }

  @Override
  public PageDTO<ScheduleDayStatisticVO> query(ScheduleDayStatisticQuery query, Long enterpriseId) {
    // 使用控制器传入的企业 ID 调用 queryScheduleDayList(...) 算出全量结果，再用 page(...) 在内存里切出当前页。
    List<ScheduleDayStatisticVO> list = queryScheduleDayList(query, enterpriseId);
    return page(list, query.getPageIndex(), query.getPageSize());
  }

  @Override
  public ResponseEntity<byte[]> export(ScheduleDayStatisticQuery query, Long enterpriseId) {
    // 1. 复用统计逻辑并转成导出专用 VO（带上“序号”和“部门合计”标记）
    List<ScheduleDayStatisticExportVO> list = exportScheduleDayList(query, enterpriseId);
    // 2. 用 FesodSheet 把结果写入内存字节流，再以 xlsx 附件形式直接返回给前端下载
    ByteArrayOutputStream out = new ByteArrayOutputStream();
    FesodSheet.write(out, ScheduleDayStatisticExportVO.class)
        .sheet("运营日报").doWrite(list);
    HttpHeaders headers = new HttpHeaders();
    headers.setContentType(MediaType.parseMediaType(
        "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet"));
    headers.setContentDisposition(ContentDisposition.attachment()
        .filename("运营日报.xlsx", StandardCharsets.UTF_8).build());
    return new ResponseEntity<>(out.toByteArray(), headers, HttpStatus.OK);
  }

  /**
   * 运营日报核心主流程：校验日期 -> 查调度员 -> 初始化底表 -> 批量算账 -> 追加部门合计。
   */
  private List<ScheduleDayStatisticVO> queryScheduleDayList(ScheduleDayStatisticQuery query, long enterpriseId) {
    if (query.getStartDate() == null || query.getEndDate() == null
        || query.getStartDate().isAfter(query.getEndDate())) {
      throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "日期范围无效");
    }
    // 第一步：只查拥有“客服角色”且未删除的员工，作为报表的基准行
    List<EmployeeDTO> employeeList = mapper.queryEmployeeList(enterpriseId, query.getDepartmentId());
    if (employeeList.isEmpty()) {
      return new ArrayList<>();
    }
    List<Long> employeeIdList = employeeList.stream().map(EmployeeDTO::getEmployeeId).toList();
    // 若前端传了指定调度员列表，必须全部属于当前企业/部门的合法调度员，否则直接返回空
    List<Long> scheduleIdList = query.getScheduleIdList();
    if (scheduleIdList != null && !scheduleIdList.isEmpty()) {
      if (!employeeIdList.containsAll(scheduleIdList)) {
        return new ArrayList<>();
      }
      employeeList = employeeList.stream().filter(e -> scheduleIdList.contains(e.getEmployeeId())).toList();
      employeeIdList = scheduleIdList;
    }
    // 第二步：先给每个调度员填好 0 值底表，保证即使名下没有运单也能在报表中占一行
    List<ScheduleDayStatisticVO> statisticVOList = employeeList.stream().map(employee -> {
      ScheduleDayStatisticVO statisticVO = new ScheduleDayStatisticVO();
      BeanUtils.copyProperties(employee, statisticVO);
      statisticVO.setWaybillCount(0);
      statisticVO.setPayableAmount(BigDecimal.ZERO);
      statisticVO.setFreightAmount(BigDecimal.ZERO);
      statisticVO.setOilCardAmount(BigDecimal.ZERO);
      statisticVO.setOilCardRate(BigDecimal.ZERO);
      statisticVO.setInCompleteOrderCount(0);
      statisticVO.setLastYearWaybillCount(0);
      statisticVO.setLastYearFreightAmount(BigDecimal.ZERO);
      statisticVO.setRate(BigDecimal.ZERO);
      return statisticVO;
    }).toList();
    // 第三步：批量回填业务指标（运单、运费、油卡、异常单、去年同期对比）
    buildScheduleDayStatisticInfo(query, enterpriseId, employeeIdList, statisticVOList);
    // 第四步：按部门分组并在每组末尾插入“部门合计”行
    return buildScheduleStatisticInfo(enterpriseId, statisticVOList);
  }

  /**
   * 批量查询并聚合每个调度员的业务指标（避免循环查库产生 N+1 问题）。
   */
  private void buildScheduleDayStatisticInfo(ScheduleDayStatisticQuery query, long enterpriseId,
      List<Long> employeeIdList, List<ScheduleDayStatisticVO> statisticVOList) {
    // 1. 查各调度员名下“未调度且未取消”的订单，作为异常数量（inCompleteOrderCount）
    List<EmployeeScheduleOrderDTO> orderDTOList = mapper.selectOrderBySchedule(enterpriseId,
        employeeIdList, query.getStartDate(), query.getEndDate());
    Map<Long, Long> orderCountMap = orderDTOList.stream()
        .collect(Collectors.groupingBy(EmployeeScheduleOrderDTO::getScheduleId, Collectors.counting()));
    // 2. 查当期有效运单
    List<EmployeeScheduleWaybillDTO> waybillDTOList = mapper.selectWaybillBySchedule(enterpriseId,
        employeeIdList, query.getStartDate(), query.getEndDate());

    if (waybillDTOList.isEmpty()) {
      return;
    }
    Map<Long, List<EmployeeScheduleWaybillDTO>> waybillDTOMap = waybillDTOList.stream()
        .collect(Collectors.groupingBy(EmployeeScheduleWaybillDTO::getScheduleId));
    // 3. 拿到所有运单 ID，一次性批量查出费用明细，区分“油卡费”和“非油卡派车费”
    List<Long> waybillIdList = waybillDTOList.stream().map(EmployeeScheduleWaybillDTO::getWaybillId).toList();
    List<WaybillCostDTO> costEntityList = mapper.selectCostByWaybillIdList(enterpriseId, waybillIdList);
    // 4. 再把起止日期整体往前推 1 年，查去年同期运单，用来算同比增减率
    List<EmployeeScheduleWaybillDTO> lastYearWaybillDTOList = mapper.selectWaybillBySchedule(enterpriseId,
        employeeIdList, query.getStartDate().minusYears(1), query.getEndDate().minusYears(1));
    Map<Long, List<EmployeeScheduleWaybillDTO>> lastYearWaybillDTOMap = lastYearWaybillDTOList.stream()
        .collect(Collectors.groupingBy(EmployeeScheduleWaybillDTO::getScheduleId));
    // 5. 在内存中按调度员逐个汇总各项指标
    for (ScheduleDayStatisticVO statisticVO : statisticVOList) {
      Long scheduleId = statisticVO.getEmployeeId();
      List<EmployeeScheduleWaybillDTO> waybillList = waybillDTOMap.getOrDefault(scheduleId, List.of());
      List<Long> waybillIds = waybillList.stream().map(EmployeeScheduleWaybillDTO::getWaybillId).toList();
      List<WaybillCostDTO> costList = costEntityList.stream()
          .filter(e -> waybillIds.contains(e.getWaybillId())).toList();
      List<EmployeeScheduleWaybillDTO> lastYearWaybillList = lastYearWaybillDTOMap.getOrDefault(scheduleId, List.of());
      statisticVO.setEnterpriseName(waybillList.stream().map(EmployeeScheduleWaybillDTO::getEnterpriseName)
          .filter(java.util.Objects::nonNull).distinct().collect(Collectors.joining(",")));
      statisticVO.setWaybillCount(waybillList.size());
      statisticVO.setPayableAmount(waybillList.stream().map(EmployeeScheduleWaybillDTO::getPayableAmount)
          .reduce(BigDecimal.ZERO, BigDecimal::add));
      // 派车金额 = 非油卡类的费用总和；油卡金额 = 分类为 OIL_CARD_COST(15) 的费用总和
      statisticVO.setFreightAmount(
          costList.stream().filter(e -> !CostItemCategoryEnum.OIL_CARD_COST.equalsValue(e.getCostItemCategory()))
              .map(WaybillCostDTO::getCostAmount).reduce(BigDecimal.ZERO, BigDecimal::add));
      statisticVO.setOilCardAmount(
          costList.stream().filter(e -> CostItemCategoryEnum.OIL_CARD_COST.equalsValue(e.getCostItemCategory()))
              .map(WaybillCostDTO::getCostAmount).reduce(BigDecimal.ZERO, BigDecimal::add));
      // 油卡占比 = 油卡金额 / 应付金额 * 100%
      statisticVO.setOilCardRate(dividePercent(statisticVO.getOilCardAmount(), statisticVO.getPayableAmount()));
      statisticVO.setInCompleteOrderCount(Math.toIntExact(orderCountMap.getOrDefault(scheduleId, 0L)));
      statisticVO.setLastYearWaybillCount(lastYearWaybillList.size());
      statisticVO
          .setLastYearFreightAmount(lastYearWaybillList.stream().map(EmployeeScheduleWaybillDTO::getPayableAmount)
              .reduce(BigDecimal.ZERO, BigDecimal::add));
      // 运单量同比增长率 = (本期运单量 - 去年同期运单量) / 去年同期运单量 * 100%
      statisticVO.setRate(dividePercent(BigDecimal.valueOf((long) statisticVO.getWaybillCount()
          - statisticVO.getLastYearWaybillCount()).setScale(4),
          BigDecimal.valueOf(statisticVO.getLastYearWaybillCount())));
    }
  }

  /**
   * 按部门分组，并在每个部门的员工明细后面插入一行“部门负责人_合计”。
   */
  private List<ScheduleDayStatisticVO> buildScheduleStatisticInfo(long enterpriseId,
      List<ScheduleDayStatisticVO> statisticVOList) {
    List<Long> departmentIdList = statisticVOList.stream().map(ScheduleDayStatisticVO::getDepartmentId).distinct()
        .toList();
    Map<Long, DepartmentManagerDTO> departmentMap = mapper.selectDepartmentManagers(enterpriseId, departmentIdList)
        .stream().collect(Collectors.toMap(DepartmentManagerDTO::getDepartmentId, e -> e));
    // 用 LinkedHashMap 保持 SQL 查出来的部门顺序不乱
    Map<Long, List<ScheduleDayStatisticVO>> statisticVOMap = statisticVOList.stream()
        .collect(
            Collectors.groupingBy(ScheduleDayStatisticVO::getDepartmentId, LinkedHashMap::new, Collectors.toList()));
    List<ScheduleDayStatisticVO> resultList = new ArrayList<>();
    for (Map.Entry<Long, List<ScheduleDayStatisticVO>> entry : statisticVOMap.entrySet()) {
      List<ScheduleDayStatisticVO> statisticList = entry.getValue();
      resultList.addAll(statisticList);
      DepartmentManagerDTO department = departmentMap.get(entry.getKey());
      if (department == null) {
        continue;
      }
      // 构造部门合计行（注意 employeeId 保持为 null，后续导出靠它识别是不是合计行）
      ScheduleDayStatisticVO statisticVO = new ScheduleDayStatisticVO();
      statisticVO.setEmployeeName((department.getManagerName() == null ? "" : department.getManagerName()) + "_合计");
      statisticVO.setDepartmentId(entry.getKey());
      statisticVO.setDepartmentName(statisticList.get(0).getDepartmentName());
      statisticVO.setWaybillCount(statisticList.stream().mapToInt(ScheduleDayStatisticVO::getWaybillCount).sum());
      statisticVO.setPayableAmount(statisticList.stream().map(ScheduleDayStatisticVO::getPayableAmount)
          .reduce(BigDecimal.ZERO, BigDecimal::add));
      statisticVO.setFreightAmount(statisticList.stream().map(ScheduleDayStatisticVO::getFreightAmount)
          .reduce(BigDecimal.ZERO, BigDecimal::add));
      statisticVO.setOilCardAmount(statisticList.stream().map(ScheduleDayStatisticVO::getOilCardAmount)
          .reduce(BigDecimal.ZERO, BigDecimal::add));
      // 部门级占比和同比增长率必须用合计后的分子/分母重算，不能直接把员工百分比相加
      statisticVO.setOilCardRate(dividePercent(statisticVO.getOilCardAmount(), statisticVO.getPayableAmount()));
      statisticVO.setInCompleteOrderCount(
          statisticList.stream().mapToInt(ScheduleDayStatisticVO::getInCompleteOrderCount).sum());
      statisticVO.setLastYearWaybillCount(
          statisticList.stream().mapToInt(ScheduleDayStatisticVO::getLastYearWaybillCount).sum());
      statisticVO.setLastYearFreightAmount(statisticList.stream().map(ScheduleDayStatisticVO::getLastYearFreightAmount)
          .reduce(BigDecimal.ZERO, BigDecimal::add));
      statisticVO.setRate(dividePercent(BigDecimal.valueOf((long) statisticVO.getWaybillCount()
          - statisticVO.getLastYearWaybillCount()).setScale(4),
          BigDecimal.valueOf(statisticVO.getLastYearWaybillCount())));
      resultList.add(statisticVO);
    }
    return resultList;
  }

  /**
   * 转换成 Excel 导出模型：普通员工行按部门内 1, 2, 3... 编号，遇到部门合计行则重置序号。
   */
  private List<ScheduleDayStatisticExportVO> exportScheduleDayList(ScheduleDayStatisticQuery query, long enterpriseId) {
    List<ScheduleDayStatisticVO> statisticVOList = queryScheduleDayList(query, enterpriseId);
    List<ScheduleDayStatisticExportVO> exportVOList = new ArrayList<>();
    int index = 1;
    for (ScheduleDayStatisticVO statisticVO : statisticVOList) {
      ScheduleDayStatisticExportVO exportVO = new ScheduleDayStatisticExportVO();
      BeanUtils.copyProperties(statisticVO, exportVO);
      // 合计行没有 employeeId，借此把序号写成“部门合计”并把下一部门的序号重新归 1
      if (statisticVO.getEmployeeId() == null) {
        exportVO.setSerialNo("部门合计");
        index = 1;
      } else {
        exportVO.setSerialNo(String.valueOf(index++));
      }
      exportVOList.add(exportVO);
    }
    return exportVOList;
  }

  // 对应原版 SmartBigDecimalUtil.dividePercent 的精度与零分母规则。
  private static BigDecimal dividePercent(BigDecimal numerator, BigDecimal denominator) {
    if (numerator.signum() == 0 || denominator.signum() <= 0) {
      return BigDecimal.ZERO;
    }
    return numerator.multiply(BigDecimal.valueOf(100)).divide(denominator, RoundingMode.HALF_UP)
        .setScale(2, RoundingMode.HALF_UP);
  }

  private static <T> PageDTO<T> page(List<T> data, long index, long size) {
    if (index < 1 || size < 1) {
      throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "分页参数必须大于零");
    }
    long offset = index - 1 > data.size() / size ? data.size() : (index - 1) * size;
    int from = (int) Math.min(offset, data.size());
    int to = (int) (from + Math.min(size, data.size() - from));
    Page<T> result = new Page<>(index, size, data.size());
    result.setRecords(data.subList(from, to));
    return PageDTO.create(result);
  }

}
