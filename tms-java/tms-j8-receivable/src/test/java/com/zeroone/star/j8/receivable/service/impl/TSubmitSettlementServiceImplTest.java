package com.zeroone.star.j8.receivable.service.impl;

import com.zeroone.star.j8.receivable.entity.TReceiveOrder;
import com.zeroone.star.j8.receivable.entity.TReceiveOrderInvoice;
import com.zeroone.star.j8.receivable.entity.TReceiveOrderMailAddress;
import com.zeroone.star.j8.receivable.entity.TReceiveOrderWaybill;
import com.zeroone.star.j8.receivable.entity.TWaybill;
import com.zeroone.star.j8.receivable.entity.TWaybillReceiveCost;
import com.zeroone.star.j8.receivable.excel.SubmitSettlementExcelRow;
import com.zeroone.star.j8.receivable.exception.BusinessException;
import com.zeroone.star.j8.receivable.mapper.TReceiveOrderInvoiceMapper;
import com.zeroone.star.j8.receivable.mapper.TReceiveOrderMailAddressMapper;
import com.zeroone.star.j8.receivable.mapper.TReceiveOrderMapper;
import com.zeroone.star.j8.receivable.mapper.TReceiveOrderWaybillMapper;
import com.zeroone.star.j8.receivable.mapper.TWaybillMapper;
import com.zeroone.star.j8.receivable.mapper.TWaybillReceiveCostMapper;
import com.zeroone.star.j8.receivable.service.ITReceiveOrderNumberService;
import com.zeroone.star.project.dto.j8.receivable.SubmitAndInvoiceDTO;
import com.zeroone.star.project.dto.j8.receivable.SubmitSettlementDTO;
import com.zeroone.star.project.query.j8.receivable.SubmitSettlementQuery;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.ArgumentCaptor;
import org.mockito.InjectMocks;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.ArgumentMatchers.anyList;
import static org.mockito.ArgumentMatchers.eq;
import static org.mockito.Mockito.never;
import static org.mockito.Mockito.times;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.verifyNoInteractions;
import static org.mockito.Mockito.when;

/**
 * <p>
 * 描述：提交核算 服务 单元测试，覆盖前置校验、归集规则、幂等、乐观锁、
 * 开票意向写入与「提交并开票」只登记待开票申请的语义
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
@ExtendWith(MockitoExtension.class)
class TSubmitSettlementServiceImplTest {

    @Mock
    private TWaybillMapper waybillMapper;

    @Mock
    private TWaybillReceiveCostMapper waybillReceiveCostMapper;

    @Mock
    private TReceiveOrderMapper receiveOrderMapper;

    @Mock
    private TReceiveOrderWaybillMapper receiveOrderWaybillMapper;

    @Mock
    private TReceiveOrderInvoiceMapper receiveOrderInvoiceMapper;

    @Mock
    private TReceiveOrderMailAddressMapper receiveOrderMailAddressMapper;

    @Mock
    private ITReceiveOrderNumberService receiveOrderNumberService;

    @InjectMocks
    private TSubmitSettlementServiceImpl submitSettlementService;

    /**
     * 弹窗选择的业务日期，用于所有用例
     */
    private static final LocalDateTime BUSINESS_DATE = LocalDateTime.of(2026, 11, 18, 9, 30);

    /**
     * 业务日期所在账期的月初，收款单 business_date 取该值
     */
    private static final LocalDateTime MONTH_START = LocalDateTime.of(2026, 11, 1, 0, 0);

    /**
     * 下一账期月初，作为账期查询的开区间上界
     */
    private static final LocalDateTime MONTH_END = LocalDateTime.of(2026, 12, 1, 0, 0);

    @Test
    @DisplayName("整批都已提交：返回 9999 提示，不写任何表")
    void submit_whenAllSubmitted_thenNoWrite() {
        when(waybillMapper.selectSubmitList(List.of(1L)))
                .thenReturn(List.of(waybill(1L, 30, 2, 1, 7L, 1L)));

        BusinessException exception = assertThrows(BusinessException.class,
                () -> submitSettlementService.submit(dto(1L)));

        assertEquals("所选运单均已提交核算", exception.getMessage());
        verify(waybillMapper, never()).updateSubmitReceiveFlag(anyList(), any(), any());
        verifyNoInteractions(receiveOrderMapper, receiveOrderWaybillMapper, waybillReceiveCostMapper,
                receiveOrderInvoiceMapper, receiveOrderMailAddressMapper);
    }

    @Test
    @DisplayName("运单不存在：整批失败并列出缺失ID")
    void submit_whenWaybillMissing_thenFail() {
        when(waybillMapper.selectSubmitList(List.of(1L, 2L)))
                .thenReturn(List.of(waybill(1L, 30, 2, 0, 7L, 1L)));

        BusinessException exception = assertThrows(BusinessException.class,
                () -> submitSettlementService.submit(dto(1L, 2L)));

        assertEquals("运单不存在：2", exception.getMessage());
        verify(waybillMapper, never()).updateSubmitReceiveFlag(anyList(), any(), any());
    }

    @Test
    @DisplayName("运单已作废：拦截提交")
    void submit_whenWaybillVoid_thenFail() {
        when(waybillMapper.selectSubmitList(List.of(1L)))
                .thenReturn(List.of(waybill(1L, 50, 2, 0, 7L, 1L)));

        BusinessException exception = assertThrows(BusinessException.class,
                () -> submitSettlementService.submit(dto(1L)));

        assertEquals("运单[YD0001]已作废，不能提交核算", exception.getMessage());
    }

    @Test
    @DisplayName("运单状态不是运输完成：拦截提交")
    void submit_whenStatusNotCompleted_thenFail() {
        when(waybillMapper.selectSubmitList(List.of(1L)))
                .thenReturn(List.of(waybill(1L, 20, 2, 0, 7L, 1L)));

        BusinessException exception = assertThrows(BusinessException.class,
                () -> submitSettlementService.submit(dto(1L)));

        assertEquals("运单[YD0001]状态不是运输完成，不能提交核算", exception.getMessage());
    }

    @Test
    @DisplayName("运单未审核通过：拦截提交")
    void submit_whenAuditNotApproved_thenFail() {
        when(waybillMapper.selectSubmitList(List.of(1L)))
                .thenReturn(List.of(waybill(1L, 30, 1, 0, 7L, 1L)));

        BusinessException exception = assertThrows(BusinessException.class,
                () -> submitSettlementService.submit(dto(1L)));

        assertEquals("运单[YD0001]未审核通过，不能提交核算", exception.getMessage());
    }

    @Test
    @DisplayName("应收金额为 0：回退查明细后仍为 0，拦截提交")
    void submit_whenReceiveAmountZero_thenFail() {
        TWaybill waybill = waybill(1L, 30, 2, 0, 7L, 1L);
        when(waybillMapper.selectSubmitList(List.of(1L))).thenReturn(List.of(waybill));
        when(waybillReceiveCostMapper.selectCostSumByWaybillIds(List.of(1L)))
                .thenReturn(List.of(cost(1L, "0.0000")));

        BusinessException exception = assertThrows(BusinessException.class,
                () -> submitSettlementService.submit(dto(1L)));

        assertEquals("运单[YD0001]应收金额为 0，不能提交核算", exception.getMessage());
        verifyNoInteractions(receiveOrderMapper);
    }

    @Test
    @DisplayName("运单已回写应收金额：直接用运单金额，不再查费用明细")
    void submit_whenWaybillHasReceiveAmount_thenSkipCostDetail() {
        when(waybillMapper.selectSubmitList(List.of(1L)))
                .thenReturn(List.of(waybillWithAmount(1L, "600.0000")));
        when(receiveOrderMapper.selectPendingByGroup(1L, 7L, MONTH_START, MONTH_END)).thenReturn(null);
        when(receiveOrderNumberService.nextReceiveOrderNumber()).thenReturn("TMS-RO-20261123-001");
        when(receiveOrderMapper.insert(any(TReceiveOrder.class))).thenAnswer(invocation -> {
            TReceiveOrder order = invocation.getArgument(0);
            order.setReceiveOrderId(9001L);
            return 1;
        });
        when(waybillMapper.updateSubmitReceiveFlag(List.of(1L), 1, BUSINESS_DATE)).thenReturn(1);

        submitSettlementService.submit(dto(1L));

        verifyNoInteractions(waybillReceiveCostMapper);
        ArgumentCaptor<TReceiveOrder> orderCaptor = ArgumentCaptor.forClass(TReceiveOrder.class);
        verify(receiveOrderMapper).insert(orderCaptor.capture());
        assertEquals(0, new BigDecimal("600.0000").compareTo(orderCaptor.getValue().getTotalAmount()));
    }

    @Test
    @DisplayName("该账期没有收款单：新建收款单，make_invoice_flag=0 且不写开票与邮寄信息")
    void submit_whenNoPendingOrder_thenCreateNewWithoutInvoice() {
        when(waybillMapper.selectSubmitList(List.of(1L, 2L)))
                .thenReturn(List.of(waybillWithAmount(1L, "1200.5000"),
                        waybillWithAmount(2L, "800.5000")));
        when(receiveOrderMapper.selectPendingByGroup(1L, 7L, MONTH_START, MONTH_END)).thenReturn(null);
        when(receiveOrderNumberService.nextReceiveOrderNumber()).thenReturn("TMS-RO-20261123-001");
        when(receiveOrderMapper.insert(any(TReceiveOrder.class))).thenAnswer(invocation -> {
            TReceiveOrder order = invocation.getArgument(0);
            order.setReceiveOrderId(9001L);
            return 1;
        });
        when(waybillMapper.updateSubmitReceiveFlag(List.of(1L, 2L), 1, BUSINESS_DATE)).thenReturn(2);

        submitSettlementService.submit(dto(1L, 2L));

        ArgumentCaptor<TReceiveOrder> orderCaptor = ArgumentCaptor.forClass(TReceiveOrder.class);
        verify(receiveOrderMapper).insert(orderCaptor.capture());
        TReceiveOrder order = orderCaptor.getValue();
        assertEquals("TMS-RO-20261123-001", order.getReceiveOrderNumber());
        assertEquals(0, new BigDecimal("2001.0000").compareTo(order.getTotalAmount()));
        assertEquals(MONTH_START, order.getBusinessDate());
        assertEquals(LocalDateTime.of(2026, 11, 30, 0, 0), order.getAccountPeriodDate());
        assertEquals(7L, order.getShipperId());
        assertEquals(1L, order.getEnterpriseId());
        assertFalse(order.getMakeInvoiceFlag(), "提交核算不得标记需要开票");
        assertNull(order.getRemark());
        assertNull(order.getAttachment());
        assertNull(order.getTaxPoint());

        @SuppressWarnings("unchecked")
        ArgumentCaptor<List<TReceiveOrderWaybill>> detailCaptor = ArgumentCaptor.forClass(List.class);
        verify(receiveOrderWaybillMapper).insertBatch(detailCaptor.capture());
        List<TReceiveOrderWaybill> details = detailCaptor.getValue();
        assertEquals(2, details.size());
        assertEquals(9001L, details.get(0).getReceiveOrderId());
        assertEquals(0, new BigDecimal("1200.5000").compareTo(details.get(0).getReceiveAmount()));
        verify(receiveOrderMapper, never()).addTotalAmount(any(), any(), any(), any(), any(), any(), any());
        verifyNoInteractions(receiveOrderInvoiceMapper, receiveOrderMailAddressMapper);
    }

    @Test
    @DisplayName("已有待对账收款单：乐观锁累加，不新建；立即可写开票子表")
    void submit_whenPendingOrderExists_thenMerge() {
        TReceiveOrder pending = pendingOrder(500L, 3L);
        when(waybillMapper.selectSubmitList(List.of(1L)))
                .thenReturn(List.of(waybillWithAmount(1L, "8800.0000")));
        when(receiveOrderMapper.selectPendingByGroup(1L, 7L, MONTH_START, MONTH_END)).thenReturn(pending);
        when(receiveOrderMapper.addTotalAmount(500L, new BigDecimal("8800.0000"), 3L,
                0, null, null, null)).thenReturn(1);
        when(waybillMapper.updateSubmitReceiveFlag(List.of(1L), 1, BUSINESS_DATE)).thenReturn(1);

        submitSettlementService.submit(dto(1L));

        verify(receiveOrderMapper).addTotalAmount(500L, new BigDecimal("8800.0000"), 3L,
                0, null, null, null);
        verify(receiveOrderMapper, never()).insert(any(TReceiveOrder.class));
        verify(receiveOrderNumberService, never()).nextReceiveOrderNumber();

        @SuppressWarnings("unchecked")
        ArgumentCaptor<List<TReceiveOrderWaybill>> detailCaptor = ArgumentCaptor.forClass(List.class);
        verify(receiveOrderWaybillMapper).insertBatch(detailCaptor.capture());
        assertEquals(500L, detailCaptor.getValue().get(0).getReceiveOrderId());
    }

    @Test
    @DisplayName("乐观锁冲突：重试一次后成功")
    void submit_whenVersionConflict_thenRetryOnce() {
        TReceiveOrder firstRead = pendingOrder(500L, 3L);
        TReceiveOrder secondRead = pendingOrder(500L, 4L);
        when(waybillMapper.selectSubmitList(List.of(1L)))
                .thenReturn(List.of(waybillWithAmount(1L, "500.0000")));
        when(receiveOrderMapper.selectPendingByGroup(1L, 7L, MONTH_START, MONTH_END))
                .thenReturn(firstRead, secondRead);
        when(receiveOrderMapper.addTotalAmount(500L, new BigDecimal("500.0000"), 3L,
                0, null, null, null)).thenReturn(0);
        when(receiveOrderMapper.addTotalAmount(500L, new BigDecimal("500.0000"), 4L,
                0, null, null, null)).thenReturn(1);
        when(waybillMapper.updateSubmitReceiveFlag(List.of(1L), 1, BUSINESS_DATE)).thenReturn(1);

        submitSettlementService.submit(dto(1L));

        verify(receiveOrderMapper, times(2)).addTotalAmount(eq(500L), any(), any(), any(), any(), any(), any());
        verify(receiveOrderMapper).addTotalAmount(500L, new BigDecimal("500.0000"), 4L,
                0, null, null, null);
    }

    @Test
    @DisplayName("混合批次：已提交的静默跳过，只处理未提交的")
    void submit_whenPartSubmitted_thenSkipSubmitted() {
        when(waybillMapper.selectSubmitList(List.of(1L, 2L)))
                .thenReturn(List.of(waybill(1L, 30, 2, 1, 7L, 1L),
                        waybillWithAmount(2L, "300.0000")));
        when(receiveOrderMapper.selectPendingByGroup(1L, 7L, MONTH_START, MONTH_END)).thenReturn(null);
        when(receiveOrderNumberService.nextReceiveOrderNumber()).thenReturn("TMS-RO-20261123-002");
        when(receiveOrderMapper.insert(any(TReceiveOrder.class))).thenReturn(1);
        when(waybillMapper.updateSubmitReceiveFlag(List.of(2L), 1, BUSINESS_DATE)).thenReturn(1);

        submitSettlementService.submit(dto(1L, 2L));

        verify(waybillMapper).updateSubmitReceiveFlag(List.of(2L), 1, BUSINESS_DATE);
        verify(waybillMapper, never()).updateSubmitReceiveFlag(List.of(1L, 2L), 1, BUSINESS_DATE);
    }

    @Test
    @DisplayName("跨货主：整批拒绝，不写任何表")
    void submit_whenDifferentShipper_thenFail() {
        when(waybillMapper.selectSubmitList(List.of(1L, 2L)))
                .thenReturn(List.of(waybillWithAmount(1L, "100.0000"),
                        waybill(2L, 30, 2, 0, 8L, 1L)));

        BusinessException exception = assertThrows(BusinessException.class,
                () -> submitSettlementService.submit(dto(1L, 2L)));

        assertEquals("只能选择同一货主的运单", exception.getMessage());
        verifyNoInteractions(receiveOrderMapper, receiveOrderWaybillMapper);
    }

    @Test
    @DisplayName("跨企业：整批拒绝，不写任何表")
    void submit_whenDifferentEnterprise_thenFail() {
        when(waybillMapper.selectSubmitList(List.of(1L, 2L)))
                .thenReturn(List.of(waybillWithAmount(1L, "100.0000"),
                        waybill(2L, 30, 2, 0, 7L, 2L)));

        BusinessException exception = assertThrows(BusinessException.class,
                () -> submitSettlementService.submit(dto(1L, 2L)));

        assertEquals("只能选择同一企业的运单", exception.getMessage());
        verifyNoInteractions(receiveOrderMapper, receiveOrderWaybillMapper);
    }

    @Test
    @DisplayName("提交并开票：make_invoice_flag 升为 1，只登记待开票信息与邮寄信息，不回写开票状态")
    void submitAndInvoice_thenRegisterInvoiceApplyOnly() {
        TReceiveOrder pending = pendingOrder(500L, 0L);
        BigDecimal taxPoint = new BigDecimal("0.0600");
        when(waybillMapper.selectSubmitList(List.of(1L, 2L)))
                .thenReturn(List.of(waybillWithAmount(1L, "1100.0000"),
                        waybillWithAmount(2L, "900.0000")));
        when(receiveOrderMapper.selectPendingByGroup(1L, 7L, MONTH_START, MONTH_END)).thenReturn(pending);
        when(receiveOrderMapper.addTotalAmount(500L, new BigDecimal("2000.0000"), 0L,
                1, taxPoint, null, null)).thenReturn(1);
        when(waybillMapper.updateSubmitReceiveFlag(List.of(1L, 2L), 1, BUSINESS_DATE)).thenReturn(2);

        submitSettlementService.submitAndInvoice(invoiceDto(1L, 2L));

        ArgumentCaptor<TReceiveOrderInvoice> invoiceCaptor =
                ArgumentCaptor.forClass(TReceiveOrderInvoice.class);
        verify(receiveOrderInvoiceMapper).insert(invoiceCaptor.capture());
        TReceiveOrderInvoice invoice = invoiceCaptor.getValue();
        assertEquals(500L, invoice.getReceiveOrderId());
        assertEquals(0, new BigDecimal("2000.0000").compareTo(invoice.getInvoiceAmount()));
        assertEquals(1, invoice.getInvoiceStatus(), "只允许写待开票");
        assertNull(invoice.getInvoiceNumber(), "本接口不得写实际发票号");
        assertNull(invoice.getInvoiceTime(), "本接口不得写开票时间");
        assertNull(invoice.getInvoiceUserId(), "本接口不得写开票人");
        assertEquals(1, invoice.getInvoiceType());
        assertEquals(1, invoice.getInvoiceKindType());
        assertEquals("91440300MA5FXXXX1X", invoice.getInvoiceNo());

        ArgumentCaptor<TReceiveOrderMailAddress> mailCaptor =
                ArgumentCaptor.forClass(TReceiveOrderMailAddress.class);
        verify(receiveOrderMailAddressMapper).insert(mailCaptor.capture());
        TReceiveOrderMailAddress mail = mailCaptor.getValue();
        assertEquals(500L, mail.getReceiveOrderId());
        assertEquals("张三", mail.getReceivePerson());
        assertEquals("13800000000", mail.getReceivePersonPhone());
        assertEquals(440000, mail.getReceiveProvinceCode());
        assertEquals("广东省", mail.getReceiveProvinceName());
        assertEquals(440300, mail.getReceiveCityCode());
        assertEquals(440305, mail.getReceiveDistrictCode());
        assertEquals("科技园XX大厦18楼", mail.getReceiveAddress());
        assertEquals("finance@example.com", mail.getEmail());
    }

    @Test
    @DisplayName("提交并开票：新建收款单时 make_invoice_flag=1 并写入税点")
    void submitAndInvoice_whenCreateNew_thenFlagYesAndTaxPoint() {
        BigDecimal taxPoint = new BigDecimal("0.0600");
        when(waybillMapper.selectSubmitList(List.of(1L)))
                .thenReturn(List.of(waybillWithAmount(1L, "1000.0000")));
        when(receiveOrderMapper.selectPendingByGroup(1L, 7L, MONTH_START, MONTH_END)).thenReturn(null);
        when(receiveOrderNumberService.nextReceiveOrderNumber()).thenReturn("TMS-RO-20261123-003");
        when(receiveOrderMapper.insert(any(TReceiveOrder.class))).thenAnswer(invocation -> {
            TReceiveOrder order = invocation.getArgument(0);
            order.setReceiveOrderId(9002L);
            return 1;
        });
        when(waybillMapper.updateSubmitReceiveFlag(List.of(1L), 1, BUSINESS_DATE)).thenReturn(1);

        submitSettlementService.submitAndInvoice(invoiceDto(1L));

        ArgumentCaptor<TReceiveOrder> orderCaptor = ArgumentCaptor.forClass(TReceiveOrder.class);
        verify(receiveOrderMapper).insert(orderCaptor.capture());
        assertTrue(orderCaptor.getValue().getMakeInvoiceFlag());
        assertEquals(0, taxPoint.compareTo(orderCaptor.getValue().getTaxPoint()));

        ArgumentCaptor<TReceiveOrderInvoice> invoiceCaptor =
                ArgumentCaptor.forClass(TReceiveOrderInvoice.class);
        verify(receiveOrderInvoiceMapper).insert(invoiceCaptor.capture());
        assertEquals(9002L, invoiceCaptor.getValue().getReceiveOrderId());
    }

    @Test
    @DisplayName("提交并开票：传入开票金额且不超过本批应收合计时按传入值登记")
    void submitAndInvoice_whenPartialAmount_thenUseRequested() {
        SubmitAndInvoiceDTO dto = invoiceDto(1L);
        dto.setInvoiceAmount(new BigDecimal("400.0000"));
        when(waybillMapper.selectSubmitList(List.of(1L)))
                .thenReturn(List.of(waybillWithAmount(1L, "1000.0000")));
        when(receiveOrderMapper.selectPendingByGroup(1L, 7L, MONTH_START, MONTH_END)).thenReturn(null);
        when(receiveOrderNumberService.nextReceiveOrderNumber()).thenReturn("TMS-RO-20261123-004");
        when(receiveOrderMapper.insert(any(TReceiveOrder.class))).thenAnswer(invocation -> {
            TReceiveOrder order = invocation.getArgument(0);
            order.setReceiveOrderId(9003L);
            return 1;
        });
        when(waybillMapper.updateSubmitReceiveFlag(List.of(1L), 1, BUSINESS_DATE)).thenReturn(1);

        submitSettlementService.submitAndInvoice(dto);

        ArgumentCaptor<TReceiveOrderInvoice> invoiceCaptor =
                ArgumentCaptor.forClass(TReceiveOrderInvoice.class);
        verify(receiveOrderInvoiceMapper).insert(invoiceCaptor.capture());
        assertEquals(0, new BigDecimal("400.0000").compareTo(invoiceCaptor.getValue().getInvoiceAmount()));
    }

    @Test
    @DisplayName("提交并开票：开票金额超过本批应收合计则报错")
    void submitAndInvoice_whenAmountExceedsBatch_thenFail() {
        SubmitAndInvoiceDTO dto = invoiceDto(1L);
        dto.setInvoiceAmount(new BigDecimal("3000.0000"));
        when(waybillMapper.selectSubmitList(List.of(1L)))
                .thenReturn(List.of(waybillWithAmount(1L, "1000.0000")));
        when(receiveOrderMapper.selectPendingByGroup(1L, 7L, MONTH_START, MONTH_END)).thenReturn(null);
        when(receiveOrderNumberService.nextReceiveOrderNumber()).thenReturn("TMS-RO-20261123-005");
        when(receiveOrderMapper.insert(any(TReceiveOrder.class))).thenAnswer(invocation -> {
            TReceiveOrder order = invocation.getArgument(0);
            order.setReceiveOrderId(9004L);
            return 1;
        });
        when(waybillMapper.updateSubmitReceiveFlag(List.of(1L), 1, BUSINESS_DATE)).thenReturn(1);

        BusinessException exception = assertThrows(BusinessException.class,
                () -> submitSettlementService.submitAndInvoice(dto));

        assertEquals("开票金额不能超过本批应收合计 1000.0000", exception.getMessage());
    }

    @Test
    @DisplayName("导出：空条件也能查，空白条件被清理掉")
    void export_whenBlankConditions_thenCleanAndQuery() {
        SubmitSettlementQuery query = new SubmitSettlementQuery();
        query.setWaybillNumber("  ");
        query.setShipperName("");
        SubmitSettlementExcelRow row = new SubmitSettlementExcelRow();
        row.setWaybillNumber("YD202611180001");
        when(waybillMapper.selectExportList(any(SubmitSettlementQuery.class))).thenReturn(List.of(row));

        List<SubmitSettlementExcelRow> rows = submitSettlementService.listExportRows(query);

        assertEquals(1, rows.size());
        assertEquals("YD202611180001", rows.get(0).getWaybillNumber());
        verify(waybillMapper).selectExportList(query);
        assertNull(query.getWaybillNumber());
        assertNull(query.getShipperName());
    }

    private SubmitSettlementDTO dto(Long... waybillIds) {
        SubmitSettlementDTO dto = new SubmitSettlementDTO();
        dto.setWaybillIds(List.of(waybillIds));
        dto.setBusinessDate(BUSINESS_DATE);
        return dto;
    }

    private SubmitAndInvoiceDTO invoiceDto(Long... waybillIds) {
        SubmitAndInvoiceDTO dto = new SubmitAndInvoiceDTO();
        dto.setWaybillIds(List.of(waybillIds));
        dto.setBusinessDate(BUSINESS_DATE);
        dto.setTaxPoint(new BigDecimal("0.0600"));
        dto.setInvoiceType(1);
        dto.setInvoiceKindType(1);
        dto.setInvoiceName("深圳某某物流有限公司");
        dto.setInvoiceNo("91440300MA5FXXXX1X");
        dto.setInvoiceRemark("随核算一起提交");
        dto.setReceivePerson("张三");
        dto.setReceivePersonPhone("13800000000");
        dto.setReceiveProvinceCode(440000);
        dto.setReceiveProvinceName("广东省");
        dto.setReceiveCityCode(440300);
        dto.setReceiveCityName("深圳市");
        dto.setReceiveDistrictCode(440305);
        dto.setReceiveDistrictName("南山区");
        dto.setReceiveAddress("科技园XX大厦18楼");
        dto.setEmail("finance@example.com");
        return dto;
    }

    private TWaybill waybill(Long waybillId, int status, int auditStatus, int submitFlag,
                             Long shipperId, Long enterpriseId) {
        TWaybill waybill = new TWaybill();
        waybill.setWaybillId(waybillId);
        waybill.setWaybillNumber("YD000" + waybillId);
        waybill.setWaybillStatus(status);
        waybill.setAuditStatus(auditStatus);
        waybill.setSubmitReceiveFlag((byte) submitFlag);
        waybill.setShipperId(shipperId);
        waybill.setEnterpriseId(enterpriseId);
        waybill.setBusinessDate(BUSINESS_DATE);
        return waybill;
    }

    /**
     * 运输完成、审核通过、未提交，且已回写应收金额的运单
     */
    private TWaybill waybillWithAmount(Long waybillId, String receiveAmount) {
        TWaybill waybill = waybill(waybillId, 30, 2, 0, 7L, 1L);
        waybill.setReceiveAmount(new BigDecimal(receiveAmount));
        return waybill;
    }

    private TWaybillReceiveCost cost(Long waybillId, String amount) {
        TWaybillReceiveCost cost = new TWaybillReceiveCost();
        cost.setWaybillId(waybillId);
        cost.setCostAmount(new BigDecimal(amount));
        return cost;
    }

    private TReceiveOrder pendingOrder(Long receiveOrderId, Long updateVersion) {
        TReceiveOrder order = new TReceiveOrder();
        order.setReceiveOrderId(receiveOrderId);
        order.setShipperId(7L);
        order.setEnterpriseId(1L);
        order.setCheckStatus(1);
        order.setDeletedFlag(Boolean.FALSE);
        order.setUpdateVersion(updateVersion);
        return order;
    }
}
