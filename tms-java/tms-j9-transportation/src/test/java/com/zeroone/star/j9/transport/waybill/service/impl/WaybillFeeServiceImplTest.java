package com.zeroone.star.j9.transport.waybill.service.impl;

import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.j9.transport.order.entity.OrderDO;
import com.zeroone.star.j9.transport.waybill.entity.*;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillFeeMapper;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillMapper;
import com.zeroone.star.j9.transport.waybill.service.support.WaybillAccessSupport;
import com.zeroone.star.j9.transport.waybill.service.support.WaybillOperationSupport;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j9.waybill.*;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;
import com.zeroone.star.project.enums.ResultStatus;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;

import java.math.BigDecimal;
import java.util.List;

import static org.assertj.core.api.Assertions.assertThat;
import static org.assertj.core.api.Assertions.assertThatThrownBy;
import static org.mockito.ArgumentMatchers.*;
import static org.mockito.Mockito.*;
import static org.mockito.Mockito.lenient;

@ExtendWith(MockitoExtension.class)
class WaybillFeeServiceImplTest {

    @Mock private UserHolder userHolder;
    @Mock private WaybillMapper waybillMapper;
    @Mock private WaybillFeeMapper feeMapper;

    private WaybillFeeServiceImpl service;
    private WaybillDO waybill;
    private OrderDO order;

    @BeforeEach
    void setUp() {
        service = spy(new WaybillFeeServiceImpl(feeMapper, waybillMapper,
                new WaybillAccessSupport(waybillMapper, userHolder), new WaybillOperationSupport(userHolder, waybillMapper)));
        when(userHolder.getCurrentUser()).thenReturn(UserDTO.builder().id("9001").username("测试员工")
                .enterpriseId(7L).userType(1).build());
        waybill = new WaybillDO();
        waybill.setWaybillId(101L);
        waybill.setOrderId(201L);
        waybill.setEnterpriseId(7L);
        waybill.setWaybillStatus(20);
        waybill.setAuditStatus(3);
        waybill.setSettleType(10);
        waybill.setCashPayStatus(0);
        waybill.setOilCardPayStatus(0);
        order = new OrderDO();
        order.setOrderId(201L);
        order.setEnterpriseId(7L);
        order.setStatus(50);
        order.setTaxPoint(new BigDecimal("9"));
        lenient().when(waybillMapper.selectOperationWaybill(101L, 7L)).thenReturn(waybill);
        lenient().when(waybillMapper.selectOrderForUpdate(201L, 7L)).thenReturn(order);
        lenient().when(waybillMapper.selectWaybillForUpdate(101L, 7L)).thenReturn(waybill);
    }

    @Test
    void modifiesOwnedDetailsAndRecalculatesFullTotalsWithBigDecimal() {
        when(feeMapper.selectPayableCostsForUpdate(101L, 7L)).thenReturn(List.of(
                payable(401L, 1, "1000", "0"), payable(402L, 10, "100", "0"), payable(403L, 15, "300", "0")));
        when(feeMapper.selectReceiveCostsForUpdate(101L, 7L)).thenReturn(List.of(receive(501L, "900"), receive(502L, "900")));
        when(feeMapper.selectActivePayOrdersForUpdate(101L, 7L)).thenReturn(List.of());
        when(feeMapper.updatePayableCosts(eq(101L), eq(7L), anyList())).thenReturn(1);
        when(waybillMapper.updateCostSummary(any(WaybillDO.class), eq(7L))).thenReturn(1);

        WaybillCostDTO request = new WaybillCostDTO();
        request.setWaybillId(101L);
        request.setCostItemList(List.of(payableRequest(401L, "1100", "已复核"),
                payableRequest(402L, "100", "原备注"), payableRequest(403L, "300", "原备注")));
        request.setReceiveCostItemList(List.of(receiveRequest(501L, "900"), receiveRequest(502L, "900")));

        service.modifyCost(request);

        verify(feeMapper).updatePayableCosts(eq(101L), eq(7L), argThat(items -> items.size() == 1
                && items.get(0).getWaybillCostId().equals(401L)));
        verify(feeMapper, never()).updateReceiveCosts(anyLong(), anyLong(), anyList());
        verify(waybillMapper).updateCostSummary(argThat(summary -> summary.getReceiveAmount().compareTo(new BigDecimal("1800")) == 0
                && summary.getPayableAmount().compareTo(new BigDecimal("1500")) == 0
                && summary.getPayableCashAmount().compareTo(new BigDecimal("1200")) == 0
                && summary.getPayableOilCardAmount().compareTo(new BigDecimal("300")) == 0
                && summary.getProfitAmount().compareTo(new BigDecimal("151.38")) == 0), eq(7L));
    }

    @Test
    void rejectsDuplicateAndForeignDetailIdsBeforeAnyWrite() {
        when(feeMapper.selectPayableCostsForUpdate(101L, 7L)).thenReturn(List.of(payable(401L, 1, "100", "0")));
        when(feeMapper.selectReceiveCostsForUpdate(101L, 7L)).thenReturn(List.of(receive(501L, "100")));
        WaybillCostDTO duplicate = request(List.of(payableRequest(401L, "110", null), payableRequest(401L, "120", null)),
                List.of(receiveRequest(501L, "100")));
        assertBusiness(() -> service.modifyCost(duplicate), "应付费用明细ID重复");
        verify(feeMapper, never()).updatePayableCosts(anyLong(), anyLong(), anyList());
        verify(waybillMapper, never()).updateCostSummary(any(), anyLong());

        WaybillCostDTO foreign = request(List.of(payableRequest(999L, "110", null)),
                List.of(receiveRequest(501L, "100")));
        assertBusiness(() -> service.modifyCost(foreign), "不属于该运单");
        verify(feeMapper, never()).updateReceiveCosts(anyLong(), anyLong(), anyList());
    }

    @Test
    void rejectsOnlyTheChangedLockedCategoryAndAllowsOtherCategory() {
        waybill.setCashPayStatus(10);
        when(feeMapper.selectPayableCostsForUpdate(101L, 7L)).thenReturn(List.of(
                payable(401L, 1, "1000", "0"), payable(403L, 15, "300", "0")));
        when(feeMapper.selectReceiveCostsForUpdate(101L, 7L)).thenReturn(List.of(receive(501L, "100")));
        when(feeMapper.selectActivePayOrdersForUpdate(101L, 7L)).thenReturn(List.of(activeOrder(0)));

        WaybillCostDTO oilOnly = request(List.of(payableRequest(401L, "1100.0000", "备注改动"),
                payableRequest(403L, "350", null)), List.of(receiveRequest(501L, "100")));
        assertBusiness(() -> service.modifyCost(oilOnly), "现金费用已进入");
        verify(feeMapper, never()).updatePayableCosts(anyLong(), anyLong(), anyList());

        WaybillCostDTO unchangedCash = request(List.of(payableRequest(401L, "1000", "0"),
                payableRequest(403L, "350", null)), List.of(receiveRequest(501L, "100")));
        when(feeMapper.updatePayableCosts(eq(101L), eq(7L), anyList())).thenReturn(1);
        when(waybillMapper.updateCostSummary(any(WaybillDO.class), eq(7L))).thenReturn(1);
        service.modifyCost(unchangedCash);
        verify(feeMapper).updatePayableCosts(eq(101L), eq(7L), argThat(items -> items.size() == 1
                && items.get(0).getWaybillCostId().equals(403L)));
    }

    @Test
    void rejectsUnknownCategoryAndInvalidLoginBeforeWrites() {
        when(feeMapper.selectPayableCostsForUpdate(101L, 7L)).thenReturn(List.of(payable(401L, null, "100", "0")));
        when(feeMapper.selectReceiveCostsForUpdate(101L, 7L)).thenReturn(List.of(receive(501L, "100")));
        assertBusiness(() -> service.modifyCost(request(List.of(payableRequest(401L, "100", null)),
                List.of(receiveRequest(501L, "100")))), "分类缺失或无效");
        verify(feeMapper, never()).updatePayableCosts(anyLong(), anyLong(), anyList());

        when(userHolder.getCurrentUser()).thenReturn(UserDTO.builder().id("bad-id").username("测试员工")
                .enterpriseId(7L).build());
        assertThatThrownBy(() -> service.modifyCost(request(List.of(payableRequest(401L, "100", null)),
                List.of(receiveRequest(501L, "100")))))
                .isInstanceOf(BusinessException.class);
    }

    @Test
    void rejectsUnapprovedWaybillBeforeReadingOrWritingFees() {
        waybill.setAuditStatus(1);
        assertBusiness(() -> service.modifyCost(request(List.of(payableRequest(401L, "100", null)),
                List.of(receiveRequest(501L, "100")))), "尚未审核通过");
        verifyNoInteractions(feeMapper);
    }

    @Test
    void validatesPrecisionAndTotalOverflowBeforeAnyWrite() {
        when(feeMapper.selectPayableCostsForUpdate(101L, 7L)).thenAnswer(call -> List.of(payable(401L, 1, "100", "0")));
        when(feeMapper.selectReceiveCostsForUpdate(101L, 7L)).thenReturn(List.of(receive(501L, "100")));
        for (String invalid : List.of("-0.0001", "0.00001", "10000000000000000")) {
            assertThatThrownBy(() -> service.modifyCost(request(List.of(payableRequest(401L, invalid, null)),
                    List.of(receiveRequest(501L, "100"))))).isInstanceOf(BusinessException.class);
        }
        when(feeMapper.selectPayableCostsForUpdate(101L, 7L)).thenReturn(List.of(
                payable(401L, 1, "9999999999999999.9999", "0"), payable(402L, 10, "0.0001", "0")));
        assertBusiness(() -> service.modifyCost(request(List.of(payableRequest(401L, "9999999999999999.9999", "0")),
                List.of(receiveRequest(501L, "100")))), "超出数据库金额精度");
        verify(feeMapper, never()).updatePayableCosts(anyLong(), anyLong(), anyList());
        verify(feeMapper, never()).updateReceiveCosts(anyLong(), anyLong(), anyList());
        verify(waybillMapper, never()).updateCostSummary(any(), anyLong());
    }

    @Test
    void cashApplicationDoesNotLockReceivablesAndMissingRequestRowsArePreserved() {
        waybill.setCashPayStatus(10);
        waybill.setSubmitReceiveFlag(true);
        when(feeMapper.selectActivePayOrdersForUpdate(101L, 7L)).thenReturn(List.of(activeOrder(0)));
        when(feeMapper.selectPayableCostsForUpdate(101L, 7L)).thenReturn(List.of(
                payable(401L, 1, "1000", "0"), payable(403L, 15, "300", "0")));
        when(feeMapper.selectReceiveCostsForUpdate(101L, 7L)).thenReturn(List.of(receive(501L, "900"), receive(502L, "900")));
        when(feeMapper.updateReceiveCosts(eq(101L), eq(7L), anyList())).thenReturn(1);
        when(waybillMapper.updateCostSummary(any(), eq(7L))).thenReturn(1);
        service.modifyCost(request(List.of(payableRequest(401L, "1000.0000", "0")),
                List.of(receiveRequest(501L, "905"))));
        verify(feeMapper, never()).updatePayableCosts(anyLong(), anyLong(), anyList());
        verify(waybillMapper).updateCostSummary(argThat(value -> value.getReceiveAmount().compareTo(new BigDecimal("1805")) == 0
                && value.getPayableAmount().compareTo(new BigDecimal("1300")) == 0), eq(7L));
        var locks = inOrder(feeMapper);
        locks.verify(feeMapper).selectActivePayOrdersForUpdate(101L, 7L);
        locks.verify(feeMapper).selectPayableCostsForUpdate(101L, 7L);
        locks.verify(feeMapper).selectReceiveCostsForUpdate(101L, 7L);
    }

    @Test
    void settlementRejectsMissingBankBeforeAllocatingNumber() {
        when(feeMapper.selectActivePayOrdersForUpdate(101L, 7L)).thenReturn(List.of());
        when(feeMapper.selectPayableCostsForUpdate(101L, 7L)).thenReturn(List.of(payable(401L, 1, "100", "0")));
        WaybillCashSettleDTO cash = new WaybillCashSettleDTO();
        cash.setWaybillId(101L); cash.setBankId(900L);
        assertBusiness(() -> service.addCashSettlement(cash), "银行卡");
        verify(service, never()).generatePayOrderNumber();
        verify(feeMapper, never()).insertPayOrder(any(), anyLong());
    }

    @Test
    void settlementRejectsAlreadyPaidCostInsteadOfRequestingTheFullAmountAgain() {
        when(feeMapper.selectActivePayOrdersForUpdate(101L, 7L)).thenReturn(List.of());
        when(feeMapper.selectPayableCostsForUpdate(101L, 7L))
                .thenReturn(List.of(payable(401L, 1, "100", "10")));

        WaybillCashSettleDTO cash = new WaybillCashSettleDTO();
        cash.setWaybillId(101L);
        cash.setBankId(900L);
        assertBusiness(() -> service.addCashSettlement(cash), "已有支付记录");
        verify(feeMapper, never()).insertPayOrder(any(), anyLong());
    }

    @Test
    void compensatesApprovalIfLocalWaybillStatusCannotBeUpdated() {
        // 审批路径用例：打开审批开关（默认关闭时审批分支不执行）
        org.springframework.test.util.ReflectionTestUtils.setField(service, "workflowEnabled", true);
        UserDTO actor = spy(UserDTO.builder().id("9001").username("测试员工").enterpriseId(7L).build());
        when(userHolder.getCurrentUser()).thenReturn(actor);
        doNothing().when(service).cancelApproval(anyLong(), anyLong(), anyLong());
        doReturn("PO-TEST-1").when(service).generatePayOrderNumber();
        doReturn(8001L).when(service).startPayOrderApproval(anyLong(), eq("PO-TEST-1"), eq(0), eq(7L), eq(9001L), isNull());
        when(feeMapper.selectActivePayOrdersForUpdate(101L, 7L)).thenReturn(List.of());
        when(feeMapper.selectPayableCostsForUpdate(101L, 7L))
                .thenReturn(List.of(payable(401L, 1, "100", "0")));
        PayOrderReceiveDO bank = new PayOrderReceiveDO();
        bank.setReceiveBankName("测试银行");
        bank.setReceiveAccountName("李四");
        bank.setReceiveBankAccount("62220000");
        when(feeMapper.selectDriverBank(101L, 7L, 900L)).thenReturn(bank);
        when(feeMapper.insertPayOrder(any(), eq(7L))).thenReturn(1);
        when(feeMapper.insertPayOrderCosts(anyLong(), anyList(), eq(7L))).thenReturn(1);
        when(feeMapper.insertPayOrderReceive(any(), eq(7L))).thenReturn(1);
        when(feeMapper.updateFlowInstanceId(anyLong(), eq(7L), eq(8001L))).thenReturn(1);
        when(waybillMapper.updatePayStatus(any(WaybillDO.class), eq(7L))).thenReturn(0);

        WaybillCashSettleDTO cash = new WaybillCashSettleDTO();
        cash.setWaybillId(101L);
        cash.setBankId(900L);
        assertBusiness(() -> service.addCashSettlement(cash), "运单结算状态更新失败");
        verify(service).cancelApproval(8001L, 7L, 9001L);
        verify(actor, times(1)).getId();
        verify(userHolder, times(1)).getCurrentUser();
    }

    @ParameterizedTest
    @ValueSource(strings = {"noUser", "noEnterprise", "zeroEnterprise", "nullId", "badId", "overflowId",
            "zeroId", "negativeId", "noName", "blankName"})
    void allFourOperationsRejectInvalidIdentityBeforeReadingBusinessData(String invalid) {
        UserDTO actor = UserDTO.builder().id("9001").username("测试员工").enterpriseId(7L).build();
        switch (invalid) {
            case "noUser" -> actor = null;
            case "noEnterprise" -> actor.setEnterpriseId(null);
            case "zeroEnterprise" -> actor.setEnterpriseId(0L);
            case "nullId" -> actor.setId(null);
            case "badId" -> actor.setId("bad-id");
            case "overflowId" -> actor.setId("9223372036854775808");
            case "zeroId" -> actor.setId("0");
            case "negativeId" -> actor.setId("-1");
            case "noName" -> actor.setUsername(null);
            case "blankName" -> actor.setUsername("  ");
            default -> throw new IllegalArgumentException(invalid);
        }
        when(userHolder.getCurrentUser()).thenReturn(actor);
        WaybillCashSettleDTO cash = new WaybillCashSettleDTO();
        cash.setWaybillId(101L); cash.setBankId(900L);
        WaybillOilCardSettleDTO oil = new WaybillOilCardSettleDTO();
        oil.setWaybillId(101L); oil.setOilCardId(1001L);
        WaybillServiceImpl cancellation = new WaybillServiceImpl(waybillMapper,
                org.mockito.Mockito.mock(com.zeroone.star.j9.transport.waybill.mapper.WaybillRouteMapper.class),
                new WaybillAccessSupport(waybillMapper, userHolder), userHolder,
                org.mockito.Mockito.mock(com.zeroone.star.project.components.excel.ExcelComponent.class),
                org.mockito.Mockito.mock(com.zeroone.star.j9.transport.waybill.mapper.WaybillVoucherMapper.class),
                org.mockito.Mockito.mock(com.zeroone.star.j9.transport.contract.mapper.ContractMapper.class),
                new WaybillOperationSupport(userHolder, waybillMapper), feeMapper);
        List<Runnable> operations = List.of(
                () -> service.modifyCost(request(List.of(payableRequest(401L, "100", null)), List.of(receiveRequest(501L, "100")))),
                () -> service.addCashSettlement(cash), () -> service.addOilCardSettlement(oil),
                () -> cancellation.modifyCancelStatus(101L));
        for (Runnable operation : operations) {
            assertThatThrownBy(operation::run).isInstanceOf(BusinessException.class)
                    .extracting(error -> ((BusinessException) error).getStatus()).isEqualTo(ResultStatus.UNAUTHORIZED);
        }
        verifyNoInteractions(waybillMapper, feeMapper);
        verify(userHolder, times(4)).getCurrentUser();
    }

    @Test
    void rejectsMismatchBetweenStoredApplicationAndWaybillStatus() {
        waybill.setCashPayStatus(0);
        when(feeMapper.selectPayableCostsForUpdate(101L, 7L)).thenReturn(List.of(payable(401L, 1, "100", "0")));
        when(feeMapper.selectReceiveCostsForUpdate(101L, 7L)).thenReturn(List.of(receive(501L, "100")));
        when(feeMapper.selectActivePayOrdersForUpdate(101L, 7L)).thenReturn(List.of(activeOrder(0)));
        assertBusiness(() -> service.modifyCost(request(List.of(payableRequest(401L, "120", "new")),
                List.of(receiveRequest(501L, "100")))), "状态不一致");
        verify(feeMapper, never()).updatePayableCosts(anyLong(), anyLong(), anyList());
    }

    private static WaybillCostDTO request(List<WaybillCostItemDTO> payable, List<WaybillReceiveCostItemDTO> receive) {
        WaybillCostDTO dto = new WaybillCostDTO();
        dto.setWaybillId(101L);
        dto.setCostItemList(payable);
        dto.setReceiveCostItemList(receive);
        return dto;
    }

    private static WaybillCostDO payable(long id, Integer category, String amount, String paid) {
        WaybillCostDO item = new WaybillCostDO();
        item.setWaybillCostId(id);
        item.setWaybillId(101L);
        item.setCostItemCategory(category);
        item.setCostAmount(new BigDecimal(amount));
        item.setPaidCostAmount(new BigDecimal(paid));
        item.setCostItemName("运费");
        item.setRemark(Integer.valueOf(1).equals(category) ? "0" : "原备注");
        return item;
    }

    private static WaybillReceiveCostDO receive(long id, String amount) {
        WaybillReceiveCostDO item = new WaybillReceiveCostDO();
        item.setWaybillReceiveCostId(id);
        item.setWaybillId(101L);
        item.setCostAmount(new BigDecimal(amount));
        item.setRemark("应收");
        return item;
    }

    private static WaybillCostItemDTO payableRequest(long id, String amount, String remark) {
        WaybillCostItemDTO item = new WaybillCostItemDTO();
        item.setWaybillCostId(id);
        item.setCostAmount(new BigDecimal(amount));
        item.setRemark(remark);
        return item;
    }

    private static WaybillReceiveCostItemDTO receiveRequest(long id, String amount) {
        WaybillReceiveCostItemDTO item = new WaybillReceiveCostItemDTO();
        item.setWaybillReceiveCostId(id);
        item.setCostAmount(new BigDecimal(amount));
        item.setRemark("应收");
        return item;
    }

    private static PayOrderDO activeOrder(int type) {
        PayOrderDO order = new PayOrderDO();
        order.setPayOrderType(type);
        order.setPayOrderStatus(10);
        return order;
    }

    private static void assertBusiness(Runnable action, String message) {
        assertThatThrownBy(action::run).isInstanceOf(BusinessException.class)
                .hasMessageContaining(message);
    }
}
