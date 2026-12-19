package com.zeroone.star.statistics.service.impl;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j10.statistics.WaybillReportDTO;
import com.zeroone.star.project.query.j10.statistics.WaybillProfitQuery;
import com.zeroone.star.project.vo.j10.statistics.WaybillProfitVO;
import com.zeroone.star.project.vo.j10.statistics.WaybillCostDetailExcelVO;
import com.zeroone.star.statistics.constant.WaybillSettleModeEnum;
import com.zeroone.star.statistics.constant.WaybillSettleTypeEnum;
import com.zeroone.star.statistics.constant.WaybillTransportModeEnum;
import com.zeroone.star.statistics.constant.WaybillPayStatusEnum;
import com.zeroone.star.statistics.mapper.WaybillProfitMapper;
import com.zeroone.star.statistics.service.waybill.WaybillProfitService;
import com.zeroone.star.statistics.service.waybill.WaybillDetailService;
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
import java.nio.charset.StandardCharsets;
import java.time.temporal.ChronoUnit;
import java.util.ArrayList;
import java.util.List;

/**
 * 运单利润：时间校验 -> 查主表 -> 批量装配明细与税额 -> 末尾加合计行。
 *
 * @author RecursiveEcho
 */
@Service
public class WaybillProfitServiceImpl implements WaybillProfitService {
  private final WaybillProfitMapper mapper;
  private final WaybillDetailService waybillDetailService;

  public WaybillProfitServiceImpl(WaybillProfitMapper mapper,
      WaybillDetailService waybillDetailService) {
    this.mapper = mapper;
    this.waybillDetailService = waybillDetailService;
  }

  @Override
  public PageDTO<WaybillProfitVO> query(WaybillProfitQuery query, long enterpriseId) {
    // 先按企业 ID 算出完整利润列表（含末尾合计行），再在内存里切出当前页
    List<WaybillProfitVO> list = queryList(query, enterpriseId);
    return page(list, query.getPageIndex(), query.getPageSize());
  }

  @Override
  public ResponseEntity<byte[]> export(WaybillProfitQuery query, long enterpriseId) {
    // 导出不分页：把全量结果里的状态枚举翻译成中文后写入 Excel 字节流返回
    List<WaybillCostDetailExcelVO> list = query4Export(query, enterpriseId);
    ByteArrayOutputStream out = new ByteArrayOutputStream();
    FesodSheet.write(out, WaybillCostDetailExcelVO.class)
        .sheet("运单利润").doWrite(list);
    HttpHeaders headers = new HttpHeaders();
    headers.setContentType(MediaType.parseMediaType(
        "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet"));
    headers.setContentDisposition(ContentDisposition.attachment()
        .filename("运单利润.xlsx", StandardCharsets.UTF_8).build());
    return new ResponseEntity<>(out.toByteArray(), headers, HttpStatus.OK);
  }

  /**
   * 运单利润核心查询：时间范围校验 -> 查主运单 -> 批量装配关联信息与费用 -> 末尾追加合计行 -> 过滤 0 元费用。
   */
  private List<WaybillProfitVO> queryList(WaybillProfitQuery queryForm, long enterpriseId) {
    // 1. 防止全表扫描：创建时间和业务时间不能同时为空
    if ((null == queryForm.getStartTime() || null == queryForm.getEndTime()) &&
        (null == queryForm.getBusinessStartDate() || null == queryForm.getBusinessEndDate())) {
      throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "创建时间、业务时间不能同时为空");
    }

    // 2. 创建时间跨度最多支持 32 天（约一个月）
    Boolean noCreateTimeSearchFlag = queryForm.getStartTime() == null || queryForm.getEndTime() == null;
    int maxCreateTimeSearchDays = 0;
    if (!noCreateTimeSearchFlag) {
      maxCreateTimeSearchDays = (int) ChronoUnit.DAYS.between(queryForm.getStartTime(), queryForm.getEndTime()) + 1;
    }
    if (maxCreateTimeSearchDays > 32) {
      throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "创建时间错误,最大支持一个月的查询");
    }

    // 3. 业务时间按月查询，跨度最多支持 1 个月
    Boolean noBusinessTimeSearchFlag = queryForm.getBusinessStartDate() == null
        || queryForm.getBusinessEndDate() == null;
    int maxBusinessTimeSearchDays = 0;
    if (!noBusinessTimeSearchFlag) {
      maxBusinessTimeSearchDays = (int) ChronoUnit.MONTHS.between(queryForm.getBusinessStartDate(),
          queryForm.getBusinessEndDate()) + 1;
    }
    if (maxBusinessTimeSearchDays > 1) {
      throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "业务时间错误,最大支持一个月的查询");
    }

    // 4. 查运单主数据并交给 WaybillDetailService 批量装配关联资料、税额和费用明细
    List<WaybillReportDTO> list = mapper.query(enterpriseId, queryForm);
    List<WaybillProfitVO> costCategoryAmountVOList = waybillDetailService.getWaybillCostByVoList(list, enterpriseId);
    // 5. 只要有数据，就在末尾追加一行全量“合计”（注意是在分页切片前追加，与原版一致）
    if (!costCategoryAmountVOList.isEmpty()) {
      costCategoryAmountVOList.add(amountStatistic(costCategoryAmountVOList));
    }
    // 6. 过滤掉金额 <= 0 的费用项，避免前端表格展示一堆无意义的 0 元列
    for (WaybillProfitVO item : costCategoryAmountVOList) {
      item.setCostList(item.getCostList().stream()
          .filter(cost -> cost.getCostAmount().compareTo(BigDecimal.ZERO) > 0).toList());
      item.setReceiveCostList(item.getReceiveCostList().stream()
          .filter(cost -> cost.getCostAmount().compareTo(BigDecimal.ZERO) > 0).toList());
    }
    return costCategoryAmountVOList;
  }

  /**
   * 汇总所有运单的利润、税额、应收、应付、司机工资和在途费用，生成末尾“合计”行。
   */
  private WaybillProfitVO amountStatistic(List<WaybillProfitVO> list) {
    WaybillProfitVO total = new WaybillProfitVO();
    total.setShortName("合计");
    total.setProfitAmount(list.stream().map(WaybillProfitVO::getProfitAmount).reduce(BigDecimal.ZERO, BigDecimal::add));
    total.setTaxAmount(list.stream().map(WaybillProfitVO::getTaxAmount).reduce(BigDecimal.ZERO, BigDecimal::add));
    total.setReceiveAmount(
        list.stream().map(WaybillProfitVO::getReceiveAmount).reduce(BigDecimal.ZERO, BigDecimal::add));
    total.setPayableAmount(
        list.stream().map(WaybillProfitVO::getPayableAmount).reduce(BigDecimal.ZERO, BigDecimal::add));
    total.setSalaryAmount(list.stream().map(WaybillProfitVO::getSalaryAmount).reduce(BigDecimal.ZERO, BigDecimal::add));
    total.setCarCostAmount(
        list.stream().map(WaybillProfitVO::getCarCostAmount).reduce(BigDecimal.ZERO, BigDecimal::add));
    total.setCostList(List.of());
    total.setReceiveCostList(List.of());
    return total;
  }

  /**
   * 转成 Excel 导出模型：补上自增序号，并把结算方式、结算类型、运输方式、付款状态翻译成中文描述。
   */
  private List<WaybillCostDetailExcelVO> query4Export(WaybillProfitQuery query, long enterpriseId) {
    // 有一些字段可以用数字映射中文的方式去枚举字段
    List<WaybillProfitVO> list = queryList(query, enterpriseId);
    List<WaybillCostDetailExcelVO> excelVOList = new ArrayList<>();
    for (int i = 0; i < list.size(); i++) {
      WaybillProfitVO item = list.get(i);
      WaybillCostDetailExcelVO excelVO = new WaybillCostDetailExcelVO();
      BeanUtils.copyProperties(item, excelVO);
      excelVO.setIndex(i + 1);
      excelVO.setSettleModeDesc(WaybillSettleModeEnum.getDesc(item.getSettleMode()));
      excelVO.setSettleTypeDesc(WaybillSettleTypeEnum.getDesc(item.getSettleType()));
      excelVO.setTransportModeName(WaybillTransportModeEnum.getDesc(item.getTransportMode()));
      excelVO.setPayStatusDesc(WaybillPayStatusEnum.getDesc(item.getPayStatus()));
      excelVOList.add(excelVO);
    }
    return excelVOList;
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
