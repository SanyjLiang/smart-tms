package com.zeroone.star.j8.receivable.service.impl;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j8.receivable.entity.ReceiveOrder;
import com.zeroone.star.j8.receivable.entity.RocDateRange;
import com.zeroone.star.j8.receivable.entity.RocOperator;
import com.zeroone.star.j8.receivable.entity.RocOrderRow;
import com.zeroone.star.j8.receivable.mapper.ReceiveOrderMapper;
import com.zeroone.star.j8.receivable.service.IRocService;
import com.zeroone.star.j8.receivable.service.RocAccess;
import com.zeroone.star.j8.receivable.service.RocConverter;
import com.zeroone.star.j8.receivable.service.RocException;
import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.dto.FileDTO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.receivable.RocConfirmDto;
import com.zeroone.star.project.dto.j8.receivable.RocInvalidDto;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.query.j8.receivable.RocExportQuery;
import com.zeroone.star.project.query.j8.receivable.RocQuery;
import com.zeroone.star.project.vo.j8.receivable.RocAccountInvoiceVO;
import com.zeroone.star.project.vo.j8.receivable.RocCheckDetailedVO;
import com.zeroone.star.project.vo.j8.receivable.RocOrderVO;
import com.zeroone.star.project.vo.j8.receivable.RocShowVO;
import jakarta.servlet.http.HttpServletResponse;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Isolation;
import org.springframework.transaction.annotation.Transactional;

import java.io.IOException;
import java.math.BigDecimal;
import java.net.URLEncoder;
import java.nio.charset.StandardCharsets;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.time.YearMonth;
import java.time.ZoneId;
import java.time.format.DateTimeParseException;
import java.util.Date;
import java.util.List;
import java.util.Objects;
import java.util.function.Supplier;

@Service
@RequiredArgsConstructor
public class RocServiceImpl implements IRocService {
    private static final long MAX_PAGE_SIZE = 200;
    /**
     * 导出不分页：一次最多拉取的记录数
     */
    private static final long EXPORT_MAX_ROWS = 50000;
    private static final int PENDING = 1;
    private static final int CONFIRMED = 2;
    private static final LocalDate LAST_SQL_DATE = LocalDate.of(9999, 12, 31);
    private final ReceiveOrderMapper mapper;
    private final RocConverter converter;
    private final RocAccess access;
    private final ExcelComponent excelComponent;

    @Override
    @Transactional(readOnly = true)
    public PageDTO<RocShowVO> queryPage(RocQuery query) {
        if (query.getPageIndex() < 1 || query.getPageSize() < 1 || query.getPageSize() > MAX_PAGE_SIZE
                || query.getPageIndex() - 1 > Long.MAX_VALUE / query.getPageSize()) {
            throw invalid("页码须为正数，每页条数须在 1 至 200 之间");
        }
        RocDateRange dates = dateRange(query);
        RocOperator operator = access.require(RocAccess.QUERY);
        Page<RocOrderRow> page = mapper.selectRocPage(new Page<>(query.getPageIndex(), query.getPageSize()),
                operator.enterpriseId(), query, dates);
        return new PageDTO<>(page.getCurrent(), page.getSize(), page.getTotal(), page.getPages(),
                page.getRecords().stream().map(converter::toSummary).toList());
    }

    @Override
    @Transactional(readOnly = true)
    public void exportOrders(RocQuery query, HttpServletResponse response) {
        RocOperator operator = access.require(RocAccess.QUERY);
        RocDateRange dates = dateRange(query);
        // 导出不分页：一次性拉取，条件与列表保持完全一致
        Page<RocOrderRow> page = mapper.selectRocPage(new Page<>(1, EXPORT_MAX_ROWS),
                operator.enterpriseId(), query, dates);
        List<RocShowVO> rows = page.getRecords().stream().map(converter::toSummary).toList();
        writeExcel(response, "收款单", RocShowVO.class, rows, RocShowVO::new);
    }

    @Override
    @Transactional(readOnly = true)
    public void exportAccountInvoices(RocExportQuery query, HttpServletResponse response) {
        RocOperator operator = access.require(RocAccess.QUERY);
        // 流程校验在 SQL 内：只导已核算（check_status=2）且需开票（make_invoice_flag=1）的运单
        List<RocAccountInvoiceVO> rows = mapper.selectRocAccountInvoiceList(
                operator.enterpriseId(), query.getWaybillId());
        writeExcel(response, "财务开票", RocAccountInvoiceVO.class, rows, RocAccountInvoiceVO::new);
    }

    @Override
    @Transactional(readOnly = true)
    public void exportCheckDetails(RocExportQuery query, HttpServletResponse response) {
        RocOperator operator = access.require(RocAccess.QUERY);
        // 流程校验在 SQL 内：只导已核算（check_status=2）的运单
        List<RocCheckDetailedVO> rows = mapper.selectRocCheckDetailedList(
                operator.enterpriseId(), query.getWaybillId());
        writeExcel(response, "对账明细", RocCheckDetailedVO.class, rows, RocCheckDetailedVO::new);
    }

    /**
     * 统一的 Excel 写出：中文文件名 + 空数据兜底表头
     *
     * @param response  响应
     * @param fileName  文件名（不含扩展名）
     * @param clazz     Excel 行类型
     * @param rows      数据行
     * @param emptyRow  空数据时用于生成表头的空对象
     */
    private <T> void writeExcel(HttpServletResponse response, String fileName, Class<T> clazz,
                                List<T> rows, Supplier<T> emptyRow) {
        // ExcelComponent 对空列表不创建 sheet，补一条空记录保证表头正常生成
        List<T> data = (rows == null || rows.isEmpty()) ? List.of(emptyRow.get()) : rows;
        try {
            String encoded = URLEncoder.encode(fileName, StandardCharsets.UTF_8).replaceAll("\\+", "%20");
            response.setContentType("application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");
            response.setCharacterEncoding(StandardCharsets.UTF_8.name());
            response.setHeader("Content-Disposition", "attachment;filename*=utf-8''" + encoded + ".xlsx");
            excelComponent.export(fileName, response.getOutputStream(), clazz, data);
        } catch (IOException e) {
            throw new RuntimeException("导出" + fileName + "失败", e);
        }
    }

    @Override
    @Transactional(readOnly = true)
    public RocOrderVO getDetail(Long receiveOrderId) {
        if (receiveOrderId == null || receiveOrderId <= 0) {
            throw invalid("收款单ID必须为正数");
        }
        RocOperator operator = access.require(RocAccess.QUERY);
        RocOrderRow row = mapper.selectRocDetail(receiveOrderId, operator.enterpriseId());
        if (row == null) {
            throw unavailable();
        }

        RocOrderVO result = converter.toDetail(row);
        result.setWaybillCharges(mapper.selectWaybillCharges(receiveOrderId, operator.enterpriseId()));
        result.setInvoices(mapper.selectInvoices(receiveOrderId, operator.enterpriseId()));
        result.setMailAddresses(mapper.selectMailAddresses(receiveOrderId));
        if (!result.getMailAddresses().isEmpty()) {
            RocOrderVO.MailAddress mail = result.getMailAddresses().get(0);
            result.setConsignee(mail.receivePerson());
            result.setTelephone(mail.receivePersonPhone());
            result.setEmail(mail.email());
        }
        result.setVerificationRecords(mapper.selectVerificationRecords(receiveOrderId));
        BigDecimal paid = result.getVerificationRecords().stream()
                .map(RocOrderVO.VerificationRecord::verificationAmount)
                .filter(Objects::nonNull)
                .reduce(BigDecimal.ZERO, BigDecimal::add);
        result.setPayAmount(paid);
        result.setRemainAmount(result.getTotalAmount().subtract(paid));
        return result;
    }

    @Override
    @Transactional
    public long confirm(RocConfirmDto dto) {
        RocOperator operator = access.require(RocAccess.CONFIRM);
        long id = dto.getReceiveOrderId();
        ReceiveOrder order = lockPendingOrder(id, operator.enterpriseId());
        LocalDateTime confirmTime = LocalDateTime.ofInstant(dto.getConfirmTime().toInstant(), RocConverter.BUSINESS_ZONE);
        if (mapper.confirmRoc(order.getReceiveOrderId(), operator, PENDING, CONFIRMED,
                confirmTime, FileDTO.firstUrl(dto.getAttachment())) != 1) {
            throw unavailable();
        }
        return id;
    }

    @Override
    @Transactional(isolation = Isolation.REPEATABLE_READ)
    public long voidOrder(RocInvalidDto dto) {
        RocOperator operator = access.require(RocAccess.VOID);
        long id = dto.getReceiveOrderId();
        lockPendingOrder(id, operator.enterpriseId());
        // 作废原因可不填，缺省写「作废」
        String remark = (dto.getDeleteRemark() == null || dto.getDeleteRemark().isBlank())
                ? "作废" : dto.getDeleteRemark().strip();
        if (mapper.voidRoc(id, operator, PENDING, remark) != 1) {
            throw hasSettlementRecords();
        }
        mapper.deleteInvoiceApplications(id);
        if (mapper.findRemainingInvoice(id) != null) {
            throw hasSettlementRecords();
        }
        mapper.releaseWaybills(id, operator.enterpriseId());
        mapper.deleteWaybillDetails(id);
        mapper.deleteMailAddresses(id);
        return id;
    }

    private ReceiveOrder lockPendingOrder(long id, long enterpriseId) {
        ReceiveOrder order = mapper.lockRoc(id, enterpriseId);
        if (order == null) {
            throw unavailable();
        }
        if (!Integer.valueOf(PENDING).equals(order.getCheckStatus())) {
            throw new RocException(ResultStatus.FAIL, "仅待核算的收款单可以执行该操作");
        }
        return order;
    }

    private static RocDateRange dateRange(RocQuery query) {
        LocalDate createStart = toCalendarDate(query.getCreateTimeStart());
        LocalDate createEnd = toCalendarDate(query.getCreateTimeEnd());
        LocalDate businessStart = toCalendarDate(query.getServerTimeStart());
        LocalDate businessEnd = toCalendarDate(query.getServerTimeEnd());
        checkRange(createStart, createEnd, "创建时间");
        checkRange(businessStart, businessEnd, "业务日期");
        if (query.getBusinessMonth() != null) {
            YearMonth month;
            try {
                month = YearMonth.parse(query.getBusinessMonth());
            } catch (DateTimeParseException exception) {
                throw invalid("账单月份格式应为 yyyy-MM");
            }
            LocalDate firstDay = month.atDay(1);
            LocalDate lastDay = month.atEndOfMonth();
            if (businessStart == null || firstDay.isAfter(businessStart)) {
                businessStart = firstDay;
            }
            if (businessEnd == null || lastDay.isBefore(businessEnd)) {
                businessEnd = lastDay;
            }
        }
        return new RocDateRange(createStart, endExclusive(createEnd), businessStart, endExclusive(businessEnd));
    }

    private static LocalDate toCalendarDate(Date date) {
        return date == null ? null : date.toInstant().atZone(ZoneId.systemDefault()).toLocalDate();
    }

    private static LocalDate endExclusive(LocalDate end) {
        return end == null || end.equals(LAST_SQL_DATE) ? null : end.plusDays(1);
    }

    private static void checkRange(LocalDate start, LocalDate end, String name) {
        if (start != null && end != null && start.isAfter(end)) {
            throw invalid(name + "起始日期不能晚于结束日期");
        }
    }

    private static RocException invalid(String message) {
        return new RocException(ResultStatus.PARAMS_INVALID, message);
    }

    private static RocException unavailable() {
        return new RocException(ResultStatus.FAIL, "收款单不存在或无法访问");
    }

    private static RocException hasSettlementRecords() {
        return new RocException(ResultStatus.FAIL, "存在已开票或核销记录的收款单不能作废");
    }
}
