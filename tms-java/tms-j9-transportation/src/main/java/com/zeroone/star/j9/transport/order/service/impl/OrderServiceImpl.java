package com.zeroone.star.j9.transport.order.service.impl;

import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j9.transport.order.constant.OrderConstants;
import com.zeroone.star.j9.transport.order.entity.OrderDO;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.zeroone.star.j9.transport.order.entity.OrderGoodsDO;
import com.zeroone.star.j9.transport.order.entity.OrderPathDO;
import com.zeroone.star.j9.transport.order.mapper.OrderWaybillMapper;
import com.zeroone.star.j9.transport.order.util.SerialNumberGenerator;
import com.zeroone.star.j9.transport.waybill.entity.WaybillDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillGoodsDO;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillGoodsMapper;
import com.zeroone.star.project.dto.j9.order.OrderAssignDriverDTO;
import com.zeroone.star.project.dto.j9.order.OrderGoodsFormDTO;
import com.zeroone.star.project.dto.j9.order.OrderGoodsItemDTO;
import com.zeroone.star.project.dto.j9.order.OrderGoodsUpdateDTO;
import com.zeroone.star.project.dto.j9.order.OrderPathDTO;
import com.zeroone.star.project.dto.j9.order.OrderUpdateDTO;
import jakarta.annotation.Resource;
import java.util.Comparator;
import org.springframework.dao.DuplicateKeyException;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.j9.transport.order.mapper.OrderMapper;
import com.zeroone.star.j9.transport.order.entity.OrderDO;
import com.zeroone.star.j9.transport.order.entity.OrderGoodsDO;
import com.zeroone.star.j9.transport.order.entity.OrderPathDO;
import com.zeroone.star.j9.transport.order.mapper.OrderGoodsMapper;
import com.zeroone.star.j9.transport.order.mapper.OrderPathMapper;
import com.zeroone.star.j9.transport.order.model.OrderDataTracer;
import com.zeroone.star.j9.transport.order.model.OrderEmployeeRef;
import com.zeroone.star.j9.transport.order.model.OrderSerialRecordRef;
import com.zeroone.star.j9.transport.order.model.OrderSerialRule;
import com.zeroone.star.j9.transport.order.model.OrderShipperRef;
import com.zeroone.star.j9.transport.order.model.OrderWaybillRef;
import com.zeroone.star.j9.transport.order.service.OrderService;
import com.zeroone.star.project.components.excel.ExcelReadListener;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j9.order.OrderAddDTO;
import com.zeroone.star.project.dto.j9.order.OrderPathDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j9.order.OrderBatchShipperDTO;
import com.zeroone.star.project.dto.j9.order.OrderExcelRowDTO;
import com.zeroone.star.project.query.j9.order.OrderPageQuery;
import com.zeroone.star.project.vo.j9.order.OrderDetailVO;
import com.zeroone.star.project.vo.j9.order.OrderGoodsVO;
import com.zeroone.star.project.vo.j9.order.OrderListVO;
import com.zeroone.star.project.vo.j9.order.OrderPathVO;
import com.zeroone.star.project.vo.j9.order.OrderImportFailVO;
import com.zeroone.star.project.vo.j9.order.OrderImportResultVO;
import jakarta.servlet.http.HttpServletRequest;
import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.math.BigDecimal;
import java.math.RoundingMode;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.time.format.DateTimeParseException;
import java.util.ArrayList;
import java.util.Collection;
import java.util.HashMap;
import java.util.HashSet;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Objects;
import java.util.Set;
import java.util.regex.Matcher;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.apache.fesod.sheet.FesodSheet;
import org.springframework.beans.BeanUtils;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.context.request.RequestContextHolder;
import org.springframework.web.context.request.ServletRequestAttributes;
import org.springframework.web.multipart.MultipartFile;

/**
 * <p>描述：订单业务实现（批量改货主、导出、导入）</p>
 * <p>版权：&copy;01星球</p>
 * 订单新增和查询实现。所有业务查询限定登录企业，关联子表在主表授权后读取。
 *
 * <p>数据访问全部收敛在 {@link OrderMapper}，不新建跨模块 Mapper；
 * 订单、运单、货主、员工、单号、操作记录均通过订单模块内的只读投影模型承载。</p>
 *
 * @author j9
 * @version 1.0.0
 */
@Slf4j
@Service
@RequiredArgsConstructor
public class OrderServiceImpl implements OrderService {

    /** 导出文件名里使用的时间格式。 */
    private static final DateTimeFormatter EXPORT_TIME_FORMATTER =
            DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");

    /** 导入时允许的“日期+时间”格式，按顺序尝试。 */
    private static final List<DateTimeFormatter> IMPORT_DATETIME_FORMATTERS = List.of(
            DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss"),
            DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss.SSS"),
            DateTimeFormatter.ISO_LOCAL_DATE_TIME,
            DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm"),
            DateTimeFormatter.ofPattern("yyyy/M/d H:mm:ss"),
            DateTimeFormatter.ofPattern("yyyy/M/d H:mm"));

    /** 导入时允许的“只有日期”格式，按顺序尝试。 */
    private static final List<DateTimeFormatter> IMPORT_DATE_FORMATTERS = List.of(
            DateTimeFormatter.ofPattern("yyyy-MM-dd"),
            DateTimeFormatter.ofPattern("yyyy/M/d"));

    /** 订单号格式中的占位符，如 [yyyy]、[mm]、[nnnn]。 */
    private static final Pattern SERIAL_TOKEN_PATTERN =
            Pattern.compile("\\[(y{2,4}|m{2}|d{2}|n{1,8})]");

    /** 金额保留 4 位小数，与数据库 decimal(20,4) 对齐。 */
    private static final int AMOUNT_SCALE = 4;

    private final OrderMapper orderMapper;
    private final OrderGoodsMapper goodsMapper;
    private final OrderPathMapper pathMapper;

    private final UserHolder userHolder;

    @Resource
    private OrderWaybillMapper orderWaybillMapper;

    @Resource
    private WaybillGoodsMapper waybillGoodsMapper;

    @Resource
    private SerialNumberGenerator serialNumberGenerator;

    /**
     * 批量修改货主：先整批校验，任一订单/运单不满足规则则整批回滚。
     *
     * @param dto          订单ID列表与新货主
     * @param enterpriseId 当前登录企业ID
     * @return 实际更新条数
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public int batchModifyShipper(OrderBatchShipperDTO dto, Long enterpriseId) {
        Long currentEnterpriseId = requireEnterpriseId(enterpriseId);
        if (dto == null || dto.getOrderIds() == null) {
            throw new BusinessException(ResultStatus.FAIL, "订单ID列表不能为空");
        }
        List<Long> orderIds = dto.getOrderIds().stream()
                .filter(Objects::nonNull)
                .distinct()
                .toList();
        if (orderIds.isEmpty()) {
            throw new BusinessException(ResultStatus.FAIL, "订单ID列表不能为空");
        }
        if (orderIds.size() > OrderConstants.MAX_BATCH_ORDER) {
            throw new BusinessException(ResultStatus.FAIL, "一次最多处理" + OrderConstants.MAX_BATCH_ORDER + "条订单");
        }
        if (dto.getShipperId() == null) {
            throw new BusinessException(ResultStatus.FAIL, "货主不能为空");
        }

        OrderShipperRef shipper = loadShippers(List.of(dto.getShipperId()), currentEnterpriseId).stream()
                .filter(item -> dto.getShipperId().equals(item.getShipperId()))
                .findFirst()
                .orElse(null);
        if (shipper == null) {
            throw new BusinessException(ResultStatus.FAIL, "货主不存在");
        }
        if (Boolean.TRUE.equals(shipper.getDeletedFlag())) {
            throw new BusinessException(ResultStatus.FAIL, "货主不存在或已删除");
        }
        if (Boolean.TRUE.equals(shipper.getDisabledFlag())) {
            throw new BusinessException(ResultStatus.FAIL, "货主已被禁用，不能作为新货主");
        }

        List<OrderDO> orders = orderMapper.selectByIdsForUpdate(orderIds, currentEnterpriseId);
        if (orders.size() != orderIds.size()) {
            Set<Long> found = orders.stream().map(OrderDO::getOrderId).collect(Collectors.toSet());
            String missing = orderIds.stream().filter(id -> !found.contains(id)).map(String::valueOf)
                    .collect(Collectors.joining("、"));
            throw new BusinessException(ResultStatus.FAIL, "订单不存在或已删除：" + missing);
        }

        List<OrderWaybillRef> waybills = orderMapper.selectActiveWaybillsByOrderIds(orderIds, currentEnterpriseId);
        List<OrderWaybillRef> submitted = waybills.stream()
                .filter(w -> Boolean.TRUE.equals(w.getSubmitReceiveFlag()))
                .toList();
        if (!submitted.isEmpty()) {
            throw new BusinessException(ResultStatus.FAIL, "以下订单已提交应收，不能修改货主："
                    + orderNosOf(orders, submitted));
        }
        List<Long> waybillIds = waybills.stream().map(OrderWaybillRef::getWaybillId).toList();
        if (!waybillIds.isEmpty() && orderMapper.countReceiveByWaybillIds(waybillIds) > 0) {
            String numbers = waybills.stream().map(OrderWaybillRef::getWaybillNumber)
                    .collect(Collectors.joining("、"));
            throw new BusinessException(ResultStatus.FAIL, "以下运单已生成收款单，不能修改货主：" + numbers);
        }

        Long operatorId = currentOperatorId();
        int updated = orderMapper.updateShipperBatch(orderIds, shipper.getShipperId(),
                shipper.getEnterpriseId(), currentEnterpriseId, dto.getShipperContact(),
                dto.getRemark(), operatorId);
        if (updated == 0) {
            throw new BusinessException(ResultStatus.FAIL, "没有订单被更新，请刷新后重试");
        }
        orderMapper.updateWaybillShipperByOrderIds(orderIds, shipper.getShipperId(),
                shipper.getEnterpriseId(), currentEnterpriseId);

        Map<Long, String> oldShipperNames = loadShipperNames(orders.stream()
                .map(OrderDO::getShipperId).collect(Collectors.toSet()), currentEnterpriseId);
        for (OrderDO order : orders) {
            String oldName = oldShipperNames.getOrDefault(order.getShipperId(),
                    String.valueOf(order.getShipperId()));
            saveTracer(order.getOrderId(), OrderConstants.TRACER_OPERATE_UPDATE,
                    "修改货主：" + oldName + " → " + shipper.getConsignor() + "；订单号 " + order.getOrderNo());
        }
        return updated;
    }

    /**
     * 按条件导出订单，表头与导入模板一致（17 列）。
     *
     * @param query        导出条件，分页参数忽略
     * @param enterpriseId 当前登录企业ID
     * @return Excel 字节流
     */
    @Override
    public byte[] exportOrders(OrderPageQuery query, Long enterpriseId) {
        Long currentEnterpriseId = requireEnterpriseId(enterpriseId);
        OrderPageQuery condition = query == null ? new OrderPageQuery() : query;
        List<OrderDO> orders = orderMapper.selectExportList(condition, currentEnterpriseId);
        List<OrderExcelRowDTO> rows = toExcelRows(orders, currentEnterpriseId);
        try (ByteArrayOutputStream out = new ByteArrayOutputStream()) {
            FesodSheet.write(out, OrderExcelRowDTO.class).sheet("订单").doWrite(rows);
            return out.toByteArray();
        } catch (IOException e) {
            throw new BusinessException(ResultStatus.FAIL, "导出Excel失败：" + e.getMessage());
        }
    }

    /**
     * 逐行导入订单：单行校验失败只记录失败明细，不影响其他行。
     *
     * @param file         订单 Excel
     * @param enterpriseId 当前登录企业ID
     * @return 导入结果
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public OrderImportResultVO importOrders(MultipartFile file, Long enterpriseId) {
        Long currentEnterpriseId = requireEnterpriseId(enterpriseId);
        checkImportFile(file);
        List<OrderExcelRowDTO> rows = parseExcel(file);
        if (rows.isEmpty()) {
            throw new BusinessException(ResultStatus.FAIL, "Excel中没有可导入的数据");
        }
        if (rows.size() > OrderConstants.MAX_IMPORT_ROWS) {
            throw new BusinessException(ResultStatus.FAIL, "单次最多导入" + OrderConstants.MAX_IMPORT_ROWS + "行");
        }

        ImportContext context = loadImportContext(rows, currentEnterpriseId);
        boolean needGenerateNumber = rows.stream().anyMatch(row -> isBlank(row.getOrderNo()));
        OrderNumberSequence sequence = needGenerateNumber ? new OrderNumberSequence() : null;

        List<OrderImportFailVO> failures = new ArrayList<>();
        Set<String> usedOrderNos = new HashSet<>();
        int success = 0;
        for (int i = 0; i < rows.size(); i++) {
            OrderExcelRowDTO row = rows.get(i);
            int rowNum = i + 1;
            try {
                OrderDO order = buildOrder(row, context, sequence, usedOrderNos);
                if (sequence != null) {
                    sequence.persistProgress();
                }
                orderMapper.insert(order);
                usedOrderNos.add(order.getOrderNo());
                saveTracer(order.getOrderId(), OrderConstants.TRACER_OPERATE_SAVE,
                        "订单导入：" + order.getOrderNo());
                success++;
            } catch (BusinessException e) {
                failures.add(buildFailure(rowNum, row.getOrderNo(), e.getMessage()));
            }
        }

        OrderImportResultVO result = new OrderImportResultVO();
        result.setTotalCount(rows.size());
        result.setSuccessCount(success);
        result.setFailCount(failures.size());
        result.setFailList(failures);
        return result;
    }

    /**
     * 校验导入文件本身。
     *
     * @param file 上传文件
     */
    private void checkImportFile(MultipartFile file) {
        if (file == null || file.isEmpty()) {
            throw new BusinessException(ResultStatus.FAIL, "请选择要导入的Excel文件");
        }
        String name = file.getOriginalFilename();
        if (name == null || !(name.toLowerCase().endsWith(".xlsx") || name.toLowerCase().endsWith(".xls"))) {
            throw new BusinessException(ResultStatus.FAIL, "仅支持 .xlsx 或 .xls 文件");
        }
    }

    /**
     * 解析第一个工作表。模板未约定工作表名称，按索引读第一个。
     *
     * @param file Excel 文件
     * @return 行数据
     */
    private List<OrderExcelRowDTO> parseExcel(MultipartFile file) {
        ExcelReadListener<OrderExcelRowDTO> listener = new ExcelReadListener<>();
        try (InputStream in = file.getInputStream()) {
            FesodSheet.read(in, OrderExcelRowDTO.class, listener).sheet(0).doRead();
        } catch (IOException e) {
            throw new BusinessException(ResultStatus.FAIL, "读取Excel文件失败");
        } catch (RuntimeException e) {
            throw new BusinessException(ResultStatus.FAIL, "Excel解析失败，请使用订单导入模板：" + rootMessage(e));
        }
        return listener.getDataList();
    }

    /**
     * 预加载导入所需的货主、员工与已有订单号，避免逐行查库。
     *
     * @param rows         Excel 行
     * @param enterpriseId 当前登录企业ID
     * @return 导入上下文
     */
    private ImportContext loadImportContext(List<OrderExcelRowDTO> rows, Long enterpriseId) {
        ImportContext context = new ImportContext();

        Set<String> shipperNames = rows.stream().map(row -> trim(row.getConsignor()))
                .filter(name -> !name.isEmpty()).collect(Collectors.toCollection(LinkedHashSet::new));
        if (!shipperNames.isEmpty()) {
            for (OrderShipperRef shipper : orderMapper.selectShippersByNames(shipperNames, enterpriseId)) {
                context.shippers.computeIfAbsent(shipper.getConsignor(), key -> new ArrayList<>()).add(shipper);
            }
        }

        Set<String> employeeNames = new LinkedHashSet<>();
        for (OrderExcelRowDTO row : rows) {
            String scheduleName = trim(row.getScheduleName());
            String createUserName = trim(row.getCreateUserName());
            if (!scheduleName.isEmpty()) {
                employeeNames.add(scheduleName);
            }
            if (!createUserName.isEmpty()) {
                employeeNames.add(createUserName);
            }
        }
        if (!employeeNames.isEmpty()) {
            for (OrderEmployeeRef employee : orderMapper.selectEmployeesByNames(employeeNames, enterpriseId)) {
                context.employees.computeIfAbsent(employee.getActualName(), key -> new ArrayList<>())
                        .add(employee);
            }
        }

        Set<String> orderNos = rows.stream().map(row -> trim(row.getOrderNo()))
                .filter(no -> !no.isEmpty()).collect(Collectors.toCollection(LinkedHashSet::new));
        if (!orderNos.isEmpty()) {
            context.existingOrderNos.addAll(orderMapper.selectExistingOrderNos(orderNos, enterpriseId));
        }
        return context;
    }

    /**
     * 校验单行并构造订单 DO。
     *
     * @param row          Excel 行
     * @param context      预加载上下文
     * @param sequence     单号生成器，可能为空
     * @param usedOrderNos 本次已占用的订单号（含导入文件内重复）
     * @return 待插入订单
     */
    private OrderDO buildOrder(OrderExcelRowDTO row, ImportContext context,
                               OrderNumberSequence sequence, Set<String> usedOrderNos) {
        String consignor = trim(row.getConsignor());
        if (consignor.isEmpty()) {
            throw new BusinessException(ResultStatus.FAIL, "货主名称不能为空");
        }
        List<OrderShipperRef> shippers = context.shippers.get(consignor);
        if (shippers == null || shippers.isEmpty()) {
            throw new BusinessException(ResultStatus.FAIL, "货主名称未匹配到货主：" + consignor);
        }
        if (shippers.size() > 1) {
            throw new BusinessException(ResultStatus.FAIL, "货主名称匹配到多个货主，请先处理重名：" + consignor);
        }
        OrderShipperRef shipper = shippers.get(0);
        if (Boolean.TRUE.equals(shipper.getDisabledFlag())) {
            throw new BusinessException(ResultStatus.FAIL, "货主已被禁用：" + consignor);
        }

        String scheduleName = trim(row.getScheduleName());
        if (scheduleName.isEmpty()) {
            throw new BusinessException(ResultStatus.FAIL, "调度员不能为空");
        }
        List<OrderEmployeeRef> scheduleEmployees = context.employees.get(scheduleName);
        if (scheduleEmployees == null || scheduleEmployees.isEmpty()) {
            throw new BusinessException(ResultStatus.FAIL, "调度员未匹配到员工：" + scheduleName);
        }
        if (scheduleEmployees.size() > 1) {
            throw new BusinessException(ResultStatus.FAIL, "调度员姓名匹配到多个员工：" + scheduleName);
        }
        OrderEmployeeRef scheduleEmployee = scheduleEmployees.get(0);
        if (Boolean.TRUE.equals(scheduleEmployee.getDisabledFlag())) {
            throw new BusinessException(ResultStatus.FAIL, "调度员已被禁用：" + scheduleName);
        }

        int businessTypeCode = parseBusinessType(row.getBusinessTypeName());
        int status = parseStatus(row.getStatusName());
        BigDecimal receiveAmount = parseAmount(row.getSingleTripReceiveAmount(), "单趟应收");
        BigDecimal freightAmount = parseAmount(row.getSingleTripFreightAmount(), "单趟应付");
        LocalDateTime loadTime = parseTime(row.getLoadTime(), "装货时间");
        LocalDateTime unloadTime = parseTime(row.getUnloadTime(), "卸货时间");
        LocalDateTime createTime = parseTime(row.getCreateTime(), "创建时间");

        checkLength(row.getContainerLocation(), 100, "提箱地点");
        checkLength(row.getPlacingLocation(), 100, "装货地点");
        checkLength(row.getUnloadingLocation(), 100, "卸货地点");
        checkLength(row.getReturnContainerLocation(), 100, "还箱地点");
        checkLength(row.getShipperContact(), 100, "客户联系人");
        checkLength(row.getShipperOrderNumber(), 100, "客户订单号");

        String createUserName = trim(row.getCreateUserName());
        Long createUserId = 0L;
        if (!createUserName.isEmpty()) {
            List<OrderEmployeeRef> creators = context.employees.get(createUserName);
            if (creators != null && creators.size() == 1) {
                createUserId = creators.get(0).getEmployeeId();
            }
        } else {
            createUserName = currentOperatorName();
            createUserId = currentOperatorId();
        }

        String orderNo = resolveOrderNo(row.getOrderNo(), sequence, context, usedOrderNos);

        OrderDO order = new OrderDO();
        order.setOrderNo(orderNo);
        order.setShipperId(shipper.getShipperId());
        order.setEnterpriseId(shipper.getEnterpriseId());
        order.setOrderType(OrderConstants.ORDER_TYPE_NORMAL);
        order.setSplitTransportFlag(Boolean.FALSE);
        order.setScheduleId(scheduleEmployee.getEmployeeId());
        order.setBusinessTypeCode(businessTypeCode);
        order.setStatus(status);
        order.setContainerLocation(trimToNull(row.getContainerLocation()));
        order.setPlacingLocation(trimToNull(row.getPlacingLocation()));
        order.setUnloadingLocation(trimToNull(row.getUnloadingLocation()));
        order.setReturnContainerLocation(trimToNull(row.getReturnContainerLocation()));
        order.setSingleTripReceiveAmount(receiveAmount);
        order.setSingleTripFreightAmount(freightAmount);
        order.setScheduleFlag(Boolean.FALSE);
        order.setTaxPoint(BigDecimal.ZERO);
        order.setLoadTime(loadTime);
        order.setUnloadTime(unloadTime);
        order.setShipperContact(trimToNull(row.getShipperContact()));
        order.setShipperOrderNumber(trimToNull(row.getShipperOrderNumber()));
        order.setDeletedFlag(Boolean.FALSE);
        order.setCreateUserId(createUserId);
        order.setCreateUserName(createUserName);
        order.setCreateTime(createTime == null ? LocalDateTime.now() : createTime);
        return order;
    }

    /**
     * 解析或生成订单号。
     *
     * @param rawNo        Excel 中的订单号
     * @param sequence     单号生成器，可能为空
     * @param context      导入上下文
     * @param usedOrderNos 本次已占用订单号
     * @return 最终订单号
     */
    private String resolveOrderNo(String rawNo, OrderNumberSequence sequence,
                                  ImportContext context, Set<String> usedOrderNos) {
        String orderNo = trim(rawNo);
        if (orderNo.isEmpty()) {
            if (sequence == null) {
                throw new BusinessException(ResultStatus.FAIL, "订单号为空且未配置订单号生成规则");
            }
            return sequence.next();
        }
        if (orderNo.length() > 100) {
            throw new BusinessException(ResultStatus.FAIL, "订单编号不能超过100个字符");
        }
        if (context.existingOrderNos.contains(orderNo)) {
            throw new BusinessException(ResultStatus.FAIL, "订单编号已存在：" + orderNo);
        }
        if (!usedOrderNos.add(orderNo)) {
            throw new BusinessException(ResultStatus.FAIL, "导入文件内订单编号重复：" + orderNo);
        }
        return orderNo;
    }

    /**
     * 解析运输类型：既接受名称也接受代码。
     *
     * @param text Excel 单元格
     * @return 运输类型代码
     */
    private int parseBusinessType(String text) {
        String value = trim(text);
        if (value.isEmpty()) {
            throw new BusinessException(ResultStatus.FAIL, "运输类型不能为空");
        }
        Integer code = OrderConstants.BUSINESS_TYPE_NAME_MAP.get(value);
        if (code == null) {
            try {
                code = Integer.valueOf(value);
            } catch (NumberFormatException e) {
                throw new BusinessException(ResultStatus.FAIL, "运输类型无法识别：" + value);
            }
        }
        if (code != OrderConstants.BUSINESS_TYPE_CONTAINER && code != OrderConstants.BUSINESS_TYPE_NORMAL) {
            throw new BusinessException(ResultStatus.FAIL, "运输类型无法识别：" + value);
        }
        return code;
    }

    /**
     * 解析订单状态：接受名称或代码，空值按“运输中”处理。
     *
     * @param text Excel 单元格
     * @return 状态代码
     */
    private int parseStatus(String text) {
        String value = trim(text);
        if (value.isEmpty()) {
            return OrderConstants.STATUS_TRANSPORTING;
        }
        Integer code = OrderConstants.STATUS_NAME_MAP.get(value);
        if (code == null) {
            try {
                code = Integer.valueOf(value);
            } catch (NumberFormatException e) {
                throw new BusinessException(ResultStatus.FAIL, "订单状态无法识别：" + value);
            }
        }
        if (code != OrderConstants.STATUS_TRANSPORTING
                && code != OrderConstants.STATUS_COMPLETED
                && code != OrderConstants.STATUS_CANCELLED) {
            throw new BusinessException(ResultStatus.FAIL, "订单状态无法识别：" + value);
        }
        return code;
    }

    /**
     * 解析金额，空值按 0 处理，负数视为非法。
     *
     * @param amount 金额
     * @param label  字段名，用于错误提示
     * @return 金额
     */
    private BigDecimal parseAmount(BigDecimal amount, String label) {
        if (amount == null) {
            return BigDecimal.ZERO.setScale(AMOUNT_SCALE, RoundingMode.HALF_UP);
        }
        if (amount.signum() < 0) {
            throw new BusinessException(ResultStatus.FAIL, label + "不能为负数");
        }
        return amount.setScale(AMOUNT_SCALE, RoundingMode.HALF_UP);
    }

    /**
     * 解析时间，空值返回 null，格式错误抛出业务异常。
     *
     * @param text  Excel 单元格
     * @param label 字段名
     * @return 时间
     */
    private LocalDateTime parseTime(String text, String label) {
        String value = trim(text);
        if (value.isEmpty()) {
            return null;
        }
        for (DateTimeFormatter formatter : IMPORT_DATETIME_FORMATTERS) {
            try {
                return LocalDateTime.parse(value, formatter);
            } catch (DateTimeParseException ignored) {
                // 继续尝试下一种格式
            }
        }
        for (DateTimeFormatter formatter : IMPORT_DATE_FORMATTERS) {
            try {
                return LocalDate.parse(value, formatter).atStartOfDay();
            } catch (DateTimeParseException ignored) {
                // 继续尝试下一种格式
            }
        }
        throw new BusinessException(ResultStatus.FAIL, label + "格式错误，应为 yyyy-MM-dd HH:mm:ss：" + value);
    }

    /**
     * 校验文本长度，超长直接判该行失败。
     *
     * @param text  文本
     * @param max   最大长度
     * @param label 字段名
     */
    private void checkLength(String text, int max, String label) {
        String value = trim(text);
        if (value.length() > max) {
            throw new BusinessException(ResultStatus.FAIL, label + "不能超过" + max + "个字符");
        }
    }

    /**
     * 订单转导出 Excel 行。
     *
     * @param orders       订单
     * @param enterpriseId 当前登录企业ID
     * @return 导出行
     */
    private List<OrderExcelRowDTO> toExcelRows(List<OrderDO> orders, Long enterpriseId) {
        if (orders.isEmpty()) {
            return List.of();
        }
        Map<Long, String> shipperNames = loadShipperNames(orders.stream()
                .map(OrderDO::getShipperId).collect(Collectors.toSet()), enterpriseId);
        Set<Long> employeeIds = orders.stream().map(OrderDO::getScheduleId)
                .filter(Objects::nonNull).collect(Collectors.toSet());
        Map<Long, String> employeeNames = employeeIds.isEmpty() ? Map.of()
                : orderMapper.selectEmployeesByIds(employeeIds, enterpriseId).stream()
                .collect(Collectors.toMap(OrderEmployeeRef::getEmployeeId,
                        OrderEmployeeRef::getActualName, (left, right) -> left));

        List<OrderExcelRowDTO> rows = new ArrayList<>(orders.size());
        for (OrderDO order : orders) {
            OrderExcelRowDTO row = new OrderExcelRowDTO();
            row.setOrderNo(order.getOrderNo());
            row.setConsignor(order.getShipperId() == null ? ""
                    : shipperNames.getOrDefault(order.getShipperId(), ""));
            row.setScheduleName(order.getScheduleId() == null ? ""
                    : employeeNames.getOrDefault(order.getScheduleId(), ""));
            row.setStatusName(OrderConstants.statusName(order.getStatus()));
            row.setBusinessTypeName(OrderConstants.businessTypeName(order.getBusinessTypeCode()));
            row.setContainerLocation(order.getContainerLocation());
            row.setPlacingLocation(order.getPlacingLocation());
            row.setUnloadingLocation(order.getUnloadingLocation());
            row.setReturnContainerLocation(order.getReturnContainerLocation());
            row.setLoadTime(formatTime(order.getLoadTime()));
            row.setUnloadTime(formatTime(order.getUnloadTime()));
            row.setSingleTripReceiveAmount(order.getSingleTripReceiveAmount());
            row.setSingleTripFreightAmount(order.getSingleTripFreightAmount());
            row.setShipperContact(order.getShipperContact());
            row.setShipperOrderNumber(order.getShipperOrderNumber());
            row.setCreateUserName(order.getCreateUserName());
            row.setCreateTime(formatTime(order.getCreateTime()));
            rows.add(row);
        }
        return rows;
    }

    /**
     * 批量加载货主。
     *
     * @param shipperIds   货主ID集合
     * @param enterpriseId 当前登录企业ID
     * @return 货主列表
     */
    private List<OrderShipperRef> loadShippers(Collection<Long> shipperIds, Long enterpriseId) {
        Set<Long> ids = shipperIds.stream().filter(Objects::nonNull).collect(Collectors.toSet());
        if (ids.isEmpty()) {
            return List.of();
        }
        return orderMapper.selectShippersByIds(ids, enterpriseId);
    }

    /**
     * 批量加载货主名称。
     *
     * @param shipperIds   货主ID集合
     * @param enterpriseId 当前登录企业ID
     * @return 货主ID到全称的映射
     */
    private Map<Long, String> loadShipperNames(Collection<Long> shipperIds, Long enterpriseId) {
        return loadShippers(shipperIds, enterpriseId).stream()
                .collect(Collectors.toMap(OrderShipperRef::getShipperId,
                        OrderShipperRef::getConsignor, (left, right) -> left));
    }

    /**
     * 拼接订单号列表，用于错误提示。
     *
     * @param orders   全部订单
     * @param waybills 命中的运单
     * @return 订单号，顿号分隔
     */
    private String orderNosOf(List<OrderDO> orders, List<OrderWaybillRef> waybills) {
        Map<Long, String> orderNos = orders.stream()
                .collect(Collectors.toMap(OrderDO::getOrderId, OrderDO::getOrderNo, (left, right) -> left));
        return waybills.stream().map(w -> orderNos.getOrDefault(w.getOrderId(), String.valueOf(w.getOrderId())))
                .distinct().collect(Collectors.joining("、"));
    }

    /**
     * 写一条单据操作记录。
     *
     * @param businessId  订单ID
     * @param operateType 操作类型
     * @param content     操作内容
     */
    private void saveTracer(Long businessId, int operateType, String content) {
        OrderDataTracer tracer = new OrderDataTracer();
        tracer.setDataTracerId(IdWorker.getId());
        tracer.setBusinessId(businessId);
        tracer.setBusinessType(OrderConstants.TRACER_BUSINESS_ORDER);
        tracer.setBusinessTypeDesc(OrderConstants.TRACER_BUSINESS_ORDER_DESC);
        tracer.setOperateType(operateType);
        tracer.setOperateTypeDesc(operateType == OrderConstants.TRACER_OPERATE_SAVE ? "保存" : "更新");
        tracer.setOperateContent(content);
        tracer.setOperatorId(currentOperatorId());
        tracer.setOperatorName(currentOperatorName());
        tracer.setOperatorType(OrderConstants.TRACER_OPERATOR_EMPLOYEE);
        tracer.setOperatorTypeDesc(OrderConstants.TRACER_OPERATOR_EMPLOYEE_DESC);
        HttpServletRequest request = currentRequest();
        if (request != null) {
            tracer.setIp(request.getRemoteAddr());
            tracer.setUserAgent(request.getHeader("User-Agent"));
        }
        tracer.setCreateTime(LocalDateTime.now());
        orderMapper.insertDataTracer(tracer);
    }

    /**
     * 构造失败明细。
     *
     * @param rowNum  行号
     * @param orderNo 订单号
     * @param reason  原因
     * @return 失败明细
     */
    private OrderImportFailVO buildFailure(int rowNum, String orderNo, String reason) {
        OrderImportFailVO failure = new OrderImportFailVO();
        failure.setRowNum(rowNum);
        failure.setOrderNo(trimToNull(orderNo));
        failure.setReason(reason);
        return failure;
    }

    /**
     * 获取当前登录用户，非 Web 线程或未登录时返回 null。
     *
     * @return 当前用户
     */
    private UserDTO currentUser() {
        try {
            return userHolder.getCurrentUser();
        } catch (RuntimeException e) {
            return null;
        }
    }

    /**
     * 获取当前请求，非 Web 线程返回 null。
     *
     * @return 请求对象
     */
    private HttpServletRequest currentRequest() {
        if (RequestContextHolder.getRequestAttributes() instanceof ServletRequestAttributes attributes) {
            return attributes.getRequest();
        }
        return null;
    }

    /**
     * 当前操作人ID。
     *
     * @return 操作人ID，无法获取时为 0
     */
    private Long currentOperatorId() {
        UserDTO user = currentUser();
        if (user == null || user.getId() == null) {
            return 0L;
        }
        try {
            return Long.valueOf(user.getId());
        } catch (NumberFormatException e) {
            return 0L;
        }
    }

    /**
     * 当前操作人名称。
     *
     * @return 操作人名称，无法获取时为“系统”
     */
    private String currentOperatorName() {
        UserDTO user = currentUser();
        return user == null || user.getUsername() == null ? "系统" : user.getUsername();
    }

    /**
     * 校验并返回当前登录企业ID；取不到企业身份时直接拒绝，所有查询和更新都必须带企业条件。
     *
     * @param enterpriseId 当前登录企业ID
     * @return 有效的企业ID
     */
    private Long requireEnterpriseId(Long enterpriseId) {
        if (enterpriseId == null || enterpriseId <= 0) {
            throw new BusinessException(ResultStatus.UNAUTHORIZED, "请先登录有效企业账号");
        }
        return enterpriseId;
    }

    /**
     * 时间格式化，空值返回空串。
     *
     * @param time 时间
     * @return 文本
     */
    private String formatTime(LocalDateTime time) {
        return time == null ? "" : time.format(EXPORT_TIME_FORMATTER);
    }

    /**
     * 去除首尾空白，null 视为空串。
     *
     * @param text 文本
     * @return 去除后的文本
     */
    private static String trim(String text) {
        return text == null ? "" : text.trim();
    }

    /**
     * 去除首尾空白，空串转 null。
     *
     * @param text 文本
     * @return 文本或 null
     */
    private static String trimToNull(String text) {
        String value = trim(text);
        return value.isEmpty() ? null : value;
    }

    /**
     * 判断空白字符串。
     *
     * @param text 文本
     * @return 是否为空
     */
    private static boolean isBlank(String text) {
        return trim(text).isEmpty();
    }

    /**
     * 取异常最内层消息，便于把 Excel 解析错误原样返回。
     *
     * @param throwable 异常
     * @return 消息
     */
    private static String rootMessage(Throwable throwable) {
        Throwable cause = throwable;
        while (cause.getCause() != null && cause.getCause() != cause) {
            cause = cause.getCause();
        }
        return cause.getMessage() == null ? throwable.getClass().getSimpleName() : cause.getMessage();
    }

    /**
     * 导入预加载上下文。
     */
    private static final class ImportContext {

        /** 货主全称到货主列表，用于识别重名。 */
        private final Map<String, List<OrderShipperRef>> shippers = new HashMap<>();

        /** 员工姓名到员工列表，用于识别重名。 */
        private final Map<String, List<OrderEmployeeRef>> employees = new HashMap<>();

        /** 数据库中已存在的订单编号。 */
        private final Set<String> existingOrderNos = new HashSet<>();
    }

    /**
     * 订单号生成器：按 t_serial_number 的格式与日周期递增，逐行落库避免重号。
     */
    private final class OrderNumberSequence {

        /** 单号规则配置。 */
        private final OrderSerialRule config;

        /** 当前日期，作为日周期键。 */
        private final LocalDate today = LocalDate.now();

        /** 当天流水记录，可能为空。 */
        private OrderSerialRecordRef record;

        /** 当前流水号。 */
        private long current;

        /** 本次是否生成过订单号。 */
        private boolean used;

        /**
         * 读取配置与当天流水。
         */
        private OrderNumberSequence() {
            this.config = orderMapper.selectSerialRuleByBusinessName(OrderConstants.SERIAL_BUSINESS_NAME);
            if (config == null) {
                throw new BusinessException(ResultStatus.FAIL, "未配置订单号生成规则（t_serial_number.business_name=订单号）");
            }
            if (config.getInitNumber() == null || config.getInitNumber() < 1) {
                throw new BusinessException(ResultStatus.FAIL, "订单号生成规则的初始值不合法");
            }
            this.record = orderMapper.selectSerialRecordForUpdate(config.getSerialNumberId(), today);
            this.current = record != null && record.getLastNumber() != null
                    ? record.getLastNumber() : config.getInitNumber() - 1L;
        }

        /**
         * 生成下一个订单号。
         *
         * @return 订单号
         */
        private String next() {
            current++;
            used = true;
            String format = config.getFormat() == null || config.getFormat().isBlank()
                    ? "TDD[yyyy][mm][dd][nnnn]" : config.getFormat();
            return formatSerial(format);
        }

        /**
         * 把规则格式渲染成订单号。
         *
         * @param format 规则格式
         * @return 订单号
         */
        private String formatSerial(String format) {
            Matcher matcher = SERIAL_TOKEN_PATTERN.matcher(format);
            StringBuilder builder = new StringBuilder();
            while (matcher.find()) {
                String token = matcher.group(1);
                String value = switch (token.charAt(0)) {
                    case 'y' -> token.length() == 4
                            ? String.valueOf(today.getYear())
                            : String.format("%02d", today.getYear() % 100);
                    case 'm' -> String.format("%02d", today.getMonthValue());
                    case 'd' -> String.format("%02d", today.getDayOfMonth());
                    default -> String.format("%0" + token.length() + "d", current);
                };
                matcher.appendReplacement(builder, Matcher.quoteReplacement(value));
            }
            matcher.appendTail(builder);
            return builder.toString();
        }

        /**
         * 把本次生成的流水号写回数据库。
         */
        private void persistProgress() {
            if (!used) {
                return;
            }
            LocalDateTime now = LocalDateTime.now();
            if (record == null) {
                OrderSerialRecordRef created = new OrderSerialRecordRef();
                created.setSerialNumberId(config.getSerialNumberId());
                created.setRecordDate(today);
                created.setLastNumber(current);
                created.setLastTime(now);
                created.setCount(1L);
                orderMapper.insertSerialRecord(created);
                record = created;
            } else {
                orderMapper.updateSerialRecordLastNumber(config.getSerialNumberId(), today, current, now);
                record.setLastNumber(current);
                record.setLastTime(now);
            }
            orderMapper.updateSerialRuleLastNumber(config.getSerialNumberId(), current, now);
        }
    }

    /** {@inheritDoc} */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long saveOrder(OrderAddDTO dto, UserDTO user) {
        long creatorId = requireUser(user);
        List<String> goodsTypes = dto.getGoodsList().stream().map(g -> g.getGoodsType()).distinct().toList();
        requireBusiness(orderMapper.selectValidGoodsTypes(goodsTypes).containsAll(goodsTypes), "货物类型不存在或已停用");
        Map<String, Object> shipper = orderMapper.selectShipper(dto.getShipperId(), user.getEnterpriseId());
        requireBusiness(shipper != null, "货主不存在、已禁用或不属于当前企业");
        requireBusiness(orderMapper.countEmployee(dto.getScheduleId(), user.getEnterpriseId()) > 0,
                "调度员不存在、已停用或不属于当前企业");
        if (dto.getTransportRouteId() != null) {
            requireBusiness(orderMapper.countRoute(dto.getTransportRouteId(), user.getEnterpriseId()) > 0,
                    "运输路线不存在、已禁用或不属于当前企业");
        }
        if (dto.getContainerBusinessTypeId() != null) {
            requireBusiness(orderMapper.countBusinessType(dto.getContainerBusinessTypeId(), user.getEnterpriseId()) > 0,
                    "业务类型不存在、已禁用或不属于当前企业");
        }
        if (dto.getCabinetId() != null) {
            requireBusiness(orderMapper.countCabinet(dto.getCabinetId(), user.getEnterpriseId()) > 0,
                    "柜型不存在、已禁用或不属于当前企业");
        }
        if (dto.getNftEnterpriseId() != null) {
            requireBusiness(orderMapper.countNetworkEnterprise(dto.getNftEnterpriseId()) > 0,
                    "网络货运平台不存在、已禁用或类型不符");
        }
        requireBusiness(dto.getPathList().stream().anyMatch(p -> Integer.valueOf(2).equals(p.getType())), "缺少装货地点");
        requireBusiness(dto.getPathList().stream().anyMatch(p -> Integer.valueOf(3).equals(p.getType())), "缺少卸货地点");

        LocalDateTime now = LocalDateTime.now();
        OrderDO order = new OrderDO();
        BeanUtils.copyProperties(dto, order);
        order.setOrderId(IdWorker.getId());
        // 使用主键构成唯一编号，避免按当日条数生成编号引起并发重复。
        order.setOrderNo("TDD" + order.getOrderId());
        order.setEnterpriseId(user.getEnterpriseId());
        order.setCreateUserId(creatorId);
        order.setCreateUserName(user.getUsername());
        order.setUpdateUserId(creatorId);
        order.setCreateTime(now);
        order.setUpdateTime(now);
        order.setStatus(50);
        order.setScheduleFlag(false);
        order.setDeletedFlag(false);
        order.setOrderType(dto.getOrderType() == null ? 1 : dto.getOrderType());
        order.setSplitTransportFlag(Boolean.TRUE.equals(dto.getSplitTransportFlag()));
        order.setTaxPoint(dto.getTaxPoint() == null ? new BigDecimal("9.00") : dto.getTaxPoint());
        Number managerId = (Number) shipper.get("manager_id");
        order.setManagerId(managerId == null ? null : managerId.longValue());
        order.setContainerLocation(locationSummary(dto.getPathList(), 1));
        order.setPlacingLocation(locationSummary(dto.getPathList(), 2));
        order.setUnloadingLocation(locationSummary(dto.getPathList(), 3));
        order.setReturnContainerLocation(locationSummary(dto.getPathList(), 4));
        checkWrite(orderMapper.insert(order));

        String orderId = order.getOrderId().toString();
        dto.getGoodsList().forEach(source -> {
            OrderGoodsDO goods = new OrderGoodsDO();
            BeanUtils.copyProperties(source, goods);
            goods.setOrderGoodsId(IdWorker.getId());
            goods.setOrderId(orderId);
            goods.setCreateTime(now);
            goods.setUpdateTime(now);
            checkWrite(goodsMapper.insert(goods));
        });
        dto.getPathList().forEach(source -> {
            OrderPathDO path = new OrderPathDO();
            BeanUtils.copyProperties(source, path);
            // 按请求顺序分配地点ID，查询按ID排序，以保留同类型多个地点的顺序。
            path.setOrderPathId(IdWorker.getId());
            path.setOrderId(orderId);
            path.setCreateTime(now);
            path.setUpdateTime(now);
            checkWrite(pathMapper.insert(path));
        });
        return order.getOrderId();
    }

    /** {@inheritDoc} */
    @Override
    @Transactional(readOnly = true)
    public PageDTO<OrderListVO> listOrderPage(OrderPageQuery query, UserDTO user) {
        requireUser(user);
        requireParameter(query != null && query.getPageIndex() > 0 && query.getPageSize() > 0, "分页参数必须大于0");
        try {
            Math.multiplyExact(query.getPageIndex() - 1, query.getPageSize());
        } catch (ArithmeticException e) {
            throw new BusinessException(ResultStatus.PARAMS_INVALID, "分页偏移超出允许范围");
        }
        Page<OrderListVO> page = orderMapper.selectOrderPage(
                new Page<>(query.getPageIndex(), query.getPageSize()), query, user.getEnterpriseId());
        List<OrderListVO> rows = page.getRecords();
        if (!rows.isEmpty()) {
            Map<Long, List<OrderGoodsVO>> goods = loadGoods(rows.stream().map(OrderListVO::getOrderId).toList(),
                    user.getEnterpriseId());
            rows.forEach(row -> row.setGoodsList(goods.getOrDefault(row.getOrderId(), List.of())));
        }
        PageDTO<OrderListVO> result = PageDTO.create(page);
        result.setRows(rows == null ? List.of() : rows);
        return result;
    }

    /** {@inheritDoc} */
    @Override
    @Transactional(readOnly = true)
    public OrderDetailVO getOrderDetail(Long orderId, UserDTO user) {
        requireUser(user);
        requireParameter(orderId != null && orderId > 0, "订单ID必须大于0");
        OrderDetailVO detail = orderMapper.selectOrderDetail(orderId, user.getEnterpriseId());
        if (detail == null) {
            throw new BusinessException(ResultStatus.FAIL, "订单不存在或无权访问");
        }
        detail.setGoodsList(loadGoods(List.of(orderId), user.getEnterpriseId()).getOrDefault(orderId, List.of()));
        detail.setPathList(pathMapper.selectList(Wrappers.<OrderPathDO>lambdaQuery()
                        .eq(OrderPathDO::getOrderId, orderId.toString()).orderByAsc(OrderPathDO::getOrderPathId))
                .stream().map(source -> {
                    OrderPathVO vo = new OrderPathVO();
                    BeanUtils.copyProperties(source, vo);
                    return vo;
                }).toList());
        return detail;
    }

    /** 一次加载本页货物，内部关联键不进入对外VO。 */
    private Map<Long, List<OrderGoodsVO>> loadGoods(List<Long> ids, Long enterpriseId) {
        Map<Long, List<OrderGoodsVO>> grouped = new HashMap<>();
        for (OrderGoodsMapper.OrderGoodsRow row : goodsMapper.selectGoods(ids, enterpriseId)) {
            OrderGoodsVO vo = new OrderGoodsVO();
            BeanUtils.copyProperties(row, vo);
            grouped.computeIfAbsent(row.getOrderId(), id -> new ArrayList<>()).add(vo);
        }
        return grouped;
    }

    /** 主表保存展示摘要，完整地址保留在地点表，不因摘要长度拒绝合法地址。 */
    private String locationSummary(List<OrderPathDTO> paths, int type) {
        String summary = paths.stream().filter(p -> Objects.equals(p.getType(), type))
                .map(p -> text(p.getProvinceName()) + text(p.getCityName()) + text(p.getDistrictName()) + text(p.getAddress()))
                .collect(Collectors.joining("；"));
        if (summary.codePointCount(0, summary.length()) > 100) {
            summary = summary.substring(0, summary.offsetByCodePoints(0, 99)) + "…";
        }
        return summary.isEmpty() ? null : summary;
    }

    private String text(String value) {
        return value == null ? "" : value;
    }

    /** 不信任前端企业字段；失效身份不能进行订单读写。 */
    private long requireUser(UserDTO user) {
        if (user == null || user.getEnterpriseId() == null || user.getEnterpriseId() <= 0
                || !Integer.valueOf(1).equals(user.getUserType()) || Byte.valueOf((byte) 0).equals(user.getIsEnabled())) {
            throw new BusinessException(ResultStatus.UNAUTHORIZED, "请使用有效企业员工身份登录");
        }
        try {
            long id = Long.parseLong(user.getId());
            if (id > 0) {
                return id;
            }
        } catch (NumberFormatException ignored) {
            // 无效身份统一作为未登录处理，不传播数字转换异常。
        }
        throw new BusinessException(ResultStatus.UNAUTHORIZED, "登录用户ID无效");
    }

    private void requireBusiness(boolean condition, String message) {
        if (!condition) {
            throw new BusinessException(ResultStatus.FAIL, message);
        }
    }

    private void checkWrite(int affected) {
        if (affected != 1) {
            throw new IllegalStateException("订单保存失败，请稍后重试");
        }
    }
    /** 请求自身的数值及组合边界，不与资源状态类业务失败混用。 */
    private void requireParameter(boolean condition, String message) {
        if (!condition) {
            throw new BusinessException(ResultStatus.PARAMS_INVALID, message);
        }
    }
    // ================= 取消 / 修改 / 分配司机 =================

    /** 订单状态：已完成 */
    private static final int STATUS_FINISHED = 60;

    /** 订单状态：已取消 */
    private static final int STATUS_CANCELLED = 70;

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void cancelOrder(Long orderId) {
        OrderDO order = lockOrder(orderId);

        if (orderMapper.countEffectiveWaybill(orderId) > 0) {
            throw new BusinessException(ResultStatus.FAIL, "该订单已分配过运单，不能取消");
        }
        if (order.getStatus() != null && order.getStatus() == STATUS_FINISHED) {
            throw new BusinessException(ResultStatus.FAIL, "订单已完成，不能取消");
        }
        if (order.getStatus() != null && order.getStatus() == STATUS_CANCELLED) {
            throw new BusinessException(ResultStatus.FAIL, "订单已取消，请勿重复操作");
        }

        int rows = orderMapper.cancelIfAllowed(orderId);
        if (rows != 1) {
            throw new BusinessException(ResultStatus.FAIL, "订单状态已变更，请刷新后重试");
        }

        orderMapper.insertCancelTracer(IdWorker.getId(), orderId, currentOperatorId(), currentOperatorName());
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void updateGoods(OrderGoodsUpdateDTO dto) {
        Long orderId = dto.getOrderId();
        lockOrder(orderId);

        String orderIdStr = String.valueOf(orderId);
        List<OrderGoodsDO> dbGoods = orderMapper.selectGoodsByOrderId(orderIdStr);
        Set<Long> dbGoodsIds = dbGoods.stream()
                .map(OrderGoodsDO::getOrderGoodsId)
                .collect(Collectors.toSet());

        Set<Long> submitIds = dto.getGoodsList().stream()
                .map(OrderGoodsItemDTO::getOrderGoodsId)
                .filter(Objects::nonNull)
                .collect(Collectors.toSet());

        for (Long id : submitIds) {
            if (!dbGoodsIds.contains(id)) {
                throw new BusinessException(ResultStatus.FAIL, "货物不存在或不属于该订单");
            }
        }

        List<Long> deleteIds = dbGoods.stream()
                .filter(g -> !submitIds.contains(g.getOrderGoodsId()))
                .map(OrderGoodsDO::getOrderGoodsId)
                .collect(Collectors.toList());
        if (!deleteIds.isEmpty()) {
            List<String> occupied = orderMapper.selectOccupiedGoodsNames(deleteIds);
            if (!occupied.isEmpty()) {
                throw new BusinessException(ResultStatus.FAIL,
                        String.join("、", occupied) + "已分配过运单，不能删除");
            }
        }

        for (Long id : deleteIds) {
            orderMapper.deleteGoods(id);
        }

        for (OrderGoodsItemDTO item : dto.getGoodsList()) {
            OrderGoodsDO goods = new OrderGoodsDO();
            goods.setOrderId(orderIdStr);
            goods.setGoodsName(item.getGoodsName());
            goods.setGoodsType(item.getGoodsType());
            goods.setGoodsQuantity(item.getGoodsQuantity());
            goods.setGoodsUnit(item.getGoodsUnit());
            goods.setRemark(item.getRemark());

            if (item.getOrderGoodsId() == null) {
                goods.setOrderGoodsId(IdWorker.getId());
                orderMapper.insertGoods(goods);
            } else {
                goods.setOrderGoodsId(item.getOrderGoodsId());
                orderMapper.updateGoods(goods);
            }
        }
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void updateOrder(OrderUpdateDTO dto) {
        Long orderId = dto.getOrderId();
        lockOrder(orderId);

        if (dto.getGoodsList() != null && !dto.getGoodsList().isEmpty()) {
            validateGoods(orderId, dto.getGoodsList());
        }

        String locContainer = null;
        String locPlacing = null;
        String locUnloading = null;
        String locReturn = null;

        if (dto.getPathList() != null) {
            List<String> containerList = new ArrayList<>();
            List<String> placingList = new ArrayList<>();
            List<String> unloadingList = new ArrayList<>();
            List<String> returnList = new ArrayList<>();

            for (OrderPathDTO p : dto.getPathList()) {
                if (p.getType() == null) {
                    continue;
                }
                String loc = (p.getProvinceName() == null ? "" : p.getProvinceName())
                        + (p.getCityName() == null ? "" : p.getCityName())
                        + (p.getDistrictName() == null ? "" : p.getDistrictName())
                        + (p.getAddress() == null ? "" : p.getAddress());

                switch (p.getType()) {
                    case 1 -> containerList.add(loc);
                    case 2 -> placingList.add(loc);
                    case 3 -> unloadingList.add(loc);
                    case 4 -> returnList.add(loc);
                    default -> { }
                }
            }

            locContainer = String.join("，", containerList);
            locPlacing = String.join("，", placingList);
            locUnloading = String.join("，", unloadingList);
            locReturn = String.join("，", returnList);
        }

        var wrapper = Wrappers.<OrderDO>lambdaUpdate().eq(OrderDO::getOrderId, orderId);
        boolean hasUpdate = false;

        if (dto.getShipperId() != null) { wrapper.set(OrderDO::getShipperId, dto.getShipperId()); hasUpdate = true; }
        if (dto.getOrderType() != null) { wrapper.set(OrderDO::getOrderType, dto.getOrderType()); hasUpdate = true; }
        if (dto.getScheduleId() != null) { wrapper.set(OrderDO::getScheduleId, dto.getScheduleId()); hasUpdate = true; }
        if (dto.getAreaId() != null) { wrapper.set(OrderDO::getAreaId, dto.getAreaId()); hasUpdate = true; }
        if (dto.getDistance() != null) { wrapper.set(OrderDO::getDistance, dto.getDistance()); hasUpdate = true; }
        if (dto.getTransportRouteId() != null) { wrapper.set(OrderDO::getTransportRouteId, dto.getTransportRouteId()); hasUpdate = true; }
        if (dto.getSingleTripReceiveAmount() != null) { wrapper.set(OrderDO::getSingleTripReceiveAmount, dto.getSingleTripReceiveAmount()); hasUpdate = true; }
        if (dto.getSingleTripFreightAmount() != null) { wrapper.set(OrderDO::getSingleTripFreightAmount, dto.getSingleTripFreightAmount()); hasUpdate = true; }
        if (dto.getTaxPoint() != null) { wrapper.set(OrderDO::getTaxPoint, dto.getTaxPoint()); hasUpdate = true; }
        if (dto.getLoadTime() != null) { wrapper.set(OrderDO::getLoadTime, dto.getLoadTime()); hasUpdate = true; }
        if (dto.getUnloadTime() != null) { wrapper.set(OrderDO::getUnloadTime, dto.getUnloadTime()); hasUpdate = true; }
        if (dto.getLatestPackingTime() != null) { wrapper.set(OrderDO::getLatestPackingTime, dto.getLatestPackingTime()); hasUpdate = true; }
        if (dto.getRemark() != null) { wrapper.set(OrderDO::getRemark, dto.getRemark()); hasUpdate = true; }
        if (dto.getShipperContact() != null) { wrapper.set(OrderDO::getShipperContact, dto.getShipperContact()); hasUpdate = true; }
        if (dto.getShipperOrderNumber() != null) { wrapper.set(OrderDO::getShipperOrderNumber, dto.getShipperOrderNumber()); hasUpdate = true; }
        if (dto.getManagerId() != null) { wrapper.set(OrderDO::getManagerId, dto.getManagerId()); hasUpdate = true; }
        if (dto.getSplitTransportFlag() != null) { wrapper.set(OrderDO::getSplitTransportFlag, dto.getSplitTransportFlag()); hasUpdate = true; }
        if (dto.getBusinessTypeCode() != null) { wrapper.set(OrderDO::getBusinessTypeCode, dto.getBusinessTypeCode()); hasUpdate = true; }
        if (dto.getContainerBusinessTypeId() != null) { wrapper.set(OrderDO::getContainerBusinessTypeId, dto.getContainerBusinessTypeId()); hasUpdate = true; }
        if (dto.getCabinetId() != null) { wrapper.set(OrderDO::getCabinetId, dto.getCabinetId()); hasUpdate = true; }
        if (dto.getNftEnterpriseId() != null) { wrapper.set(OrderDO::getNftEnterpriseId, dto.getNftEnterpriseId()); hasUpdate = true; }

        String finalContainer = dto.getPathList() != null ? locContainer : dto.getContainerLocation();
        if (finalContainer != null) { wrapper.set(OrderDO::getContainerLocation, finalContainer); hasUpdate = true; }
        String finalPlacing = dto.getPathList() != null ? locPlacing : dto.getPlacingLocation();
        if (finalPlacing != null) { wrapper.set(OrderDO::getPlacingLocation, finalPlacing); hasUpdate = true; }
        String finalUnloading = dto.getPathList() != null ? locUnloading : dto.getUnloadingLocation();
        if (finalUnloading != null) { wrapper.set(OrderDO::getUnloadingLocation, finalUnloading); hasUpdate = true; }
        String finalReturn = dto.getPathList() != null ? locReturn : dto.getReturnContainerLocation();
        if (finalReturn != null) { wrapper.set(OrderDO::getReturnContainerLocation, finalReturn); hasUpdate = true; }

        if (hasUpdate) {
            orderMapper.update(null, wrapper);
        }

        if (dto.getPathList() != null) {
            String orderIdStr = String.valueOf(orderId);
            orderMapper.deletePathByOrderId(orderIdStr);
            if (!dto.getPathList().isEmpty()) {
                List<OrderPathDO> paths = dto.getPathList().stream().map(p -> {
                    OrderPathDO entity = new OrderPathDO();
                    entity.setOrderPathId(IdWorker.getId());
                    entity.setOrderId(orderIdStr);
                    entity.setType(p.getType());
                    entity.setProvince(p.getProvince());
                    entity.setProvinceName(p.getProvinceName());
                    entity.setCity(p.getCity());
                    entity.setCityName(p.getCityName());
                    entity.setDistrict(p.getDistrict());
                    entity.setDistrictName(p.getDistrictName());
                    entity.setAddress(p.getAddress());
                    entity.setContactName(p.getContactName());
                    entity.setContactPhone(p.getContactPhone());
                    entity.setLongitude(p.getLongitude());
                    entity.setLatitude(p.getLatitude());
                    return entity;
                }).collect(Collectors.toList());
                orderMapper.insertPathBatch(paths);
            }
        }

        if (dto.getGoodsList() != null && !dto.getGoodsList().isEmpty()) {
            applyGoods(orderId, dto.getGoodsList());
        }
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void assignDriver(OrderAssignDriverDTO dto) {
        Long orderId = dto.getOrderId();
        OrderDO order = lockOrder(orderId);
        UserDTO user = currentUser();

        if (order.getStatus() != null && order.getStatus() == STATUS_CANCELLED) {
            throw new BusinessException(ResultStatus.FAIL, "订单已取消，不能分配司机");
        }

        Long enterpriseId = user.getEnterpriseId();
        if (orderMapper.countDriver(dto.getDriverId(), enterpriseId) == 0) {
            throw new BusinessException(ResultStatus.FAIL, "司机不存在或不属于当前企业");
        }
        if (orderMapper.countVehicle(dto.getVehicleId(), enterpriseId) == 0) {
            throw new BusinessException(ResultStatus.FAIL, "车辆不存在或不属于当前企业");
        }
        if (dto.getFleetId() != null && orderMapper.countFleet(dto.getFleetId(), enterpriseId) == 0) {
            throw new BusinessException(ResultStatus.FAIL, "车队不存在或不属于当前企业");
        }

        if (dto.getGoodsFormList() == null || dto.getGoodsFormList().isEmpty()) {
            throw new BusinessException(ResultStatus.FAIL, "货物信息不能为空");
        }
        List<OrderGoodsFormDTO> goodsList = dto.getGoodsFormList().stream()
                .filter(g -> g.getGoodsQuantity() != null
                        && g.getGoodsQuantity().compareTo(BigDecimal.ZERO) > 0)
                .collect(Collectors.toList());
        if (goodsList.isEmpty()) {
            throw new BusinessException(ResultStatus.FAIL, "货物信息错误，货物量不能为0");
        }

        String orderIdStr = String.valueOf(orderId);
        List<OrderGoodsDO> dbGoods = orderMapper.selectGoodsByOrderId(orderIdStr);
        Map<Long, OrderGoodsDO> goodsMap = dbGoods.stream()
                .collect(Collectors.toMap(OrderGoodsDO::getOrderGoodsId, g -> g));
        for (OrderGoodsFormDTO g : goodsList) {
            if (g.getOrderItemId() == null || !goodsMap.containsKey(g.getOrderItemId())) {
                throw new BusinessException(ResultStatus.FAIL, "货物不存在或不属于该订单");
            }
        }

        BigDecimal receiveAmount = dto.getReceiveAmount() == null ? BigDecimal.ZERO : dto.getReceiveAmount();
        BigDecimal cashAmount = dto.getCashAmount() == null ? BigDecimal.ZERO : dto.getCashAmount();
        BigDecimal oilCardAmount = dto.getOilCardAmount() == null ? BigDecimal.ZERO : dto.getOilCardAmount();
        BigDecimal payableAmount = cashAmount.add(oilCardAmount);
        BigDecimal profitAmount = receiveAmount.subtract(payableAmount);
        String routeName = buildRouteName(orderId);

        WaybillDO waybill = new WaybillDO();
        waybill.setOrderId(orderId);
        waybill.setShipperId(order.getShipperId());
        waybill.setEnterpriseId(order.getEnterpriseId());
        waybill.setOrderType(order.getOrderType());
        waybill.setNftEnterpriseId(order.getNftEnterpriseId());
        waybill.setSplitTransportFlag(order.getSplitTransportFlag());
        waybill.setTaxPoint(order.getTaxPoint() == null ? BigDecimal.ZERO : order.getTaxPoint());
        waybill.setDistance(order.getDistance());
        waybill.setDriverId(dto.getDriverId());
        waybill.setVehicleId(dto.getVehicleId());
        waybill.setFleetId(dto.getFleetId());
        waybill.setSettleType(dto.getFleetId() == null ? 10 : 20);
        waybill.setSettleMode(dto.getSettleMode());
        waybill.setTransportMode(dto.getTransportMode());
        waybill.setBusinessDate(dto.getBusinessDate() == null ? null : dto.getBusinessDate().atStartOfDay());
        waybill.setLoadTime(dto.getLoadTime());
        waybill.setUnloadTime(dto.getUnloadTime());
        waybill.setContainerNumber(dto.getContainerNumber());
        waybill.setLeadSealNumber(dto.getLeadSealNumber());
        waybill.setRemark(dto.getRemark());
        waybill.setReceiveAmount(receiveAmount);
        waybill.setPayableCashAmount(cashAmount);
        waybill.setPayableOilCardAmount(oilCardAmount);
        waybill.setPayableAmount(payableAmount);
        waybill.setProfitAmount(profitAmount);
        waybill.setWaybillStatus(20);
        waybill.setAuditStatus(1);
        waybill.setRouteName(routeName);
        waybill.setCreateUserId(currentOperatorId());
        waybill.setCreateUserName(currentOperatorName());

        Long waybillId = null;
        for (int i = 0; i < 3; i++) {
            waybill.setWaybillId(null);
            waybill.setWaybillNumber(serialNumberGenerator.generate(OrderConstants.SERIAL_BUSINESS_NAME_WAYBILL));
            try {
                orderWaybillMapper.insert(waybill);
                waybillId = waybill.getWaybillId();
                break;
            } catch (DuplicateKeyException e) {
                if (i == 2) {
                    throw new BusinessException(ResultStatus.FAIL, "运单号生成失败，请重试");
                }
            }
        }
        if (waybillId == null) {
            throw new BusinessException(ResultStatus.FAIL, "运单创建失败，请重试");
        }

        for (OrderGoodsFormDTO g : goodsList) {
            OrderGoodsDO src = goodsMap.get(g.getOrderItemId());
            WaybillGoodsDO wg = new WaybillGoodsDO();
            wg.setWaybillGoodsId(IdWorker.getId());
            wg.setWaybillId(waybillId);
            wg.setOrderId(orderId);
            wg.setOrderGoodsId(src.getOrderGoodsId());
            wg.setGoodsName(src.getGoodsName());
            wg.setGoodsType(src.getGoodsType());
            wg.setGoodsUnit(src.getGoodsUnit());
            wg.setGoodsQuantity(g.getGoodsQuantity());
            wg.setRemark(g.getRemark());
            waybillGoodsMapper.insert(wg);
        }

        BigDecimal orderTotal = dbGoods.stream()
                .map(OrderGoodsDO::getGoodsQuantity)
                .filter(Objects::nonNull)
                .reduce(BigDecimal.ZERO, BigDecimal::add);
        BigDecimal allocated = orderMapper.sumAllocatedQuantity(orderId);
        boolean allScheduled = allocated.compareTo(orderTotal) >= 0;

        // 与参考项目一致：全部货物分配完时订单状态推进为已完成(60)；已取消订单不推进
        boolean promote = allScheduled
                && order.getStatus() != null
                && order.getStatus() != OrderConstants.STATUS_CANCELLED;
        orderMapper.update(null, Wrappers.<OrderDO>lambdaUpdate()
                .eq(OrderDO::getOrderId, orderId)
                .set(OrderDO::getScheduleFlag, allScheduled)
                .set(promote, OrderDO::getStatus, OrderConstants.STATUS_COMPLETED));
    }

    /** 锁订单行 + 企业校验 */
    private OrderDO lockOrder(Long orderId) {
        UserDTO user = currentUser();
        if (user == null || user.getEnterpriseId() == null || user.getEnterpriseId() <= 0) {
            throw new BusinessException(ResultStatus.UNAUTHORIZED, "请先登录有效企业账号");
        }
        List<OrderDO> locked = orderMapper.selectByIdsForUpdate(List.of(orderId), user.getEnterpriseId());
        if (locked == null || locked.isEmpty()) {
            throw new BusinessException(ResultStatus.FAIL, "订单不存在或无权访问");
        }
        return locked.get(0);
    }

    /** 货物校验（只读，失败抛异常） */
    private void validateGoods(Long orderId, List<OrderGoodsItemDTO> goodsList) {
        String orderIdStr = String.valueOf(orderId);
        List<OrderGoodsDO> dbGoods = orderMapper.selectGoodsByOrderId(orderIdStr);
        Set<Long> dbGoodsIds = dbGoods.stream()
                .map(OrderGoodsDO::getOrderGoodsId)
                .collect(Collectors.toSet());

        Set<Long> submitIds = goodsList.stream()
                .map(OrderGoodsItemDTO::getOrderGoodsId)
                .filter(Objects::nonNull)
                .collect(Collectors.toSet());

        for (Long id : submitIds) {
            if (!dbGoodsIds.contains(id)) {
                throw new BusinessException(ResultStatus.FAIL, "货物不存在或不属于该订单");
            }
        }

        List<Long> deleteIds = dbGoodsIds.stream()
                .filter(id -> !submitIds.contains(id))
                .collect(Collectors.toList());
        if (!deleteIds.isEmpty()) {
            List<String> occupied = orderMapper.selectOccupiedGoodsNames(deleteIds);
            if (!occupied.isEmpty()) {
                throw new BusinessException(ResultStatus.FAIL,
                        String.join("、", occupied) + "已分配过运单，不能删除");
            }
        }
    }

    private void applyGoods(Long orderId, List<OrderGoodsItemDTO> goodsList) {
        String orderIdStr = String.valueOf(orderId);

        List<OrderGoodsDO> dbGoods = orderMapper.selectGoodsByOrderId(orderIdStr);
        Set<Long> submitIds = goodsList.stream()
                .map(OrderGoodsItemDTO::getOrderGoodsId)
                .filter(Objects::nonNull)
                .collect(Collectors.toSet());

        for (OrderGoodsDO old : dbGoods) {
            if (!submitIds.contains(old.getOrderGoodsId())) {
                orderMapper.deleteGoods(old.getOrderGoodsId());
            }
        }

        for (OrderGoodsItemDTO item : goodsList) {
            OrderGoodsDO goods = new OrderGoodsDO();
            goods.setOrderId(orderIdStr);
            goods.setGoodsName(item.getGoodsName());
            goods.setGoodsType(item.getGoodsType());
            goods.setGoodsQuantity(item.getGoodsQuantity());
            goods.setGoodsUnit(item.getGoodsUnit());
            goods.setRemark(item.getRemark());

            if (item.getOrderGoodsId() == null) {
                goods.setOrderGoodsId(IdWorker.getId());
                orderMapper.insertGoods(goods);
            } else {
                goods.setOrderGoodsId(item.getOrderGoodsId());
                orderMapper.updateGoods(goods);
            }
        }
    }

    /** 路线名：装货城市 - 卸货城市（type=2 最早、type=3 最晚） */
    private String buildRouteName(Long orderId) {
        List<OrderPathDO> paths = orderMapper.selectPathByOrderId(String.valueOf(orderId));
        if (paths == null || paths.isEmpty()) {
            return "";
        }
        String loadCity = paths.stream()
                .filter(p -> p.getType() != null && p.getType() == 2)
                .min(Comparator.comparing(OrderPathDO::getOrderPathId))
                .map(OrderPathDO::getCityName).orElse("");
        String unloadCity = paths.stream()
                .filter(p -> p.getType() != null && p.getType() == 3)
                .max(Comparator.comparing(OrderPathDO::getOrderPathId))
                .map(OrderPathDO::getCityName).orElse("");
        return (loadCity.isEmpty() || unloadCity.isEmpty()) ? "" : loadCity + "-" + unloadCity;
    }
}