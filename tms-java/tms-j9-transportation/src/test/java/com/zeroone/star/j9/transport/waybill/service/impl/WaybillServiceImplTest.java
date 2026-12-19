package com.zeroone.star.j9.transport.waybill.service.impl;

import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.j9.transport.waybill.entity.PayOrderDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillDO;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillFeeMapper;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillMapper;
import com.zeroone.star.j9.transport.waybill.service.support.WaybillAccessSupport;
import com.zeroone.star.j9.transport.waybill.service.support.WaybillOperationSupport;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;

import java.util.List;

import static org.assertj.core.api.Assertions.assertThat;
import static org.assertj.core.api.Assertions.assertThatThrownBy;
import static org.mockito.ArgumentMatchers.*;
import static org.mockito.Mockito.*;
import static org.mockito.Mockito.lenient;

@ExtendWith(MockitoExtension.class)
class WaybillServiceImplTest {

    @Mock private UserHolder userHolder;
    @Mock private WaybillMapper waybillMapper;
    @Mock private WaybillFeeMapper feeMapper;

    private WaybillServiceImpl service;

    @BeforeEach
    void setUp() {
        service = spy(new WaybillServiceImpl(waybillMapper,
                org.mockito.Mockito.mock(com.zeroone.star.j9.transport.waybill.mapper.WaybillRouteMapper.class),
                new WaybillAccessSupport(waybillMapper, userHolder), userHolder,
                org.mockito.Mockito.mock(com.zeroone.star.project.components.excel.ExcelComponent.class),
                org.mockito.Mockito.mock(com.zeroone.star.j9.transport.waybill.mapper.WaybillVoucherMapper.class),
                org.mockito.Mockito.mock(com.zeroone.star.j9.transport.contract.mapper.ContractMapper.class),
                new WaybillOperationSupport(userHolder, waybillMapper), feeMapper));
        when(userHolder.getCurrentUser()).thenReturn(UserDTO.builder().id("9001").username("测试员工")
                .enterpriseId(7L).userType(1).build());
    }

    @Test
    void cancellationChecksAllLocalRulesBeforeCallingExternalWorkflow() {
        WaybillDO waybill = waybill(20, false, null, null);
        prepareWaybill(waybill);
        when(feeMapper.selectActivePayOrdersForUpdate(101L, 7L)).thenReturn(List.of(activeOrder()));

        assertBusiness("存在有效付款记录", () -> service.modifyCancelStatus(101L));
        verify(service, never()).cancelApproval(anyLong(), anyLong(), anyLong());
        verify(waybillMapper, never()).updateCancelStatus(anyLong(), anyLong(), anyInt());
    }

    @Test
    void cancellationRejectsMissingOrderGoods() {
        prepareWaybill(waybill(20, false, null, null));

        when(waybillMapper.updateCancelStatus(101L, 7L, 20)).thenReturn(1);
        assertThatThrownBy(() -> service.modifyCancelStatus(101L))
                .isInstanceOf(BusinessException.class).hasMessageContaining("订单货物缺失");
    }

    @Test
    void cancellationRefusesInvalidWorkflowAndAlreadyAccountedWaybill() {
        WaybillDO waitingWithInvalidFlow = waybill(20, false, 1, 0L);
        prepareWaybill(waitingWithInvalidFlow);
        when(feeMapper.selectActivePayOrdersForUpdate(101L, 7L)).thenReturn(List.of());
        assertBusiness("流程实例无效", () -> service.modifyCancelStatus(101L));
        verify(service, never()).recalculateOrderSchedule(anyLong(), anyLong());

        WaybillDO accounted = waybill(20, true, null, null);
        prepareWaybill(accounted);
        assertBusiness("已提交应收核算", () -> service.modifyCancelStatus(101L));
    }

    @Test
    void completedApprovedWaybillKeepsHistoricalFlowWithoutCancellingIt() {
        doNothing().when(service).recalculateOrderSchedule(anyLong(), anyLong());
        prepareWaybill(waybill(30, false, 3, 8001L));
        when(feeMapper.selectActivePayOrdersForUpdate(101L, 7L)).thenReturn(List.of());
        when(waybillMapper.updateCancelStatus(101L, 7L, 30)).thenReturn(1);
        service.modifyCancelStatus(101L);
        verify(service, never()).cancelApproval(anyLong(), anyLong(), anyLong());
        verify(service).recalculateOrderSchedule(201L, 7L);
    }

    @Test
    void waitingWithoutInstanceCanBeCancelledAsInReference() {
        doNothing().when(service).recalculateOrderSchedule(anyLong(), anyLong());
        prepareWaybill(waybill(10, false, 1, null));
        when(feeMapper.selectActivePayOrdersForUpdate(101L, 7L)).thenReturn(List.of());
        when(waybillMapper.updateCancelStatus(101L, 7L, 10)).thenReturn(1);
        service.modifyCancelStatus(101L);
        verify(service, never()).cancelApproval(anyLong(), anyLong(), anyLong());
        verify(service).recalculateOrderSchedule(201L, 7L);
    }

    @Test
    void cancellationFailureStopsBeforeLocalWrite() {
        // 审批撤销路径用例：打开审批开关
        org.springframework.test.util.ReflectionTestUtils.setField(service, "workflowEnabled", true);
        prepareWaybill(waybill(20, false, 1, 8001L));
        when(feeMapper.selectActivePayOrdersForUpdate(101L, 7L)).thenReturn(List.of());
        doThrow(new IllegalStateException("审批撤销失败")).when(service).cancelApproval(8001L, 7L, 9001L);
        assertThatThrownBy(() -> service.modifyCancelStatus(101L)).hasMessage("审批撤销失败");
        verify(waybillMapper, never()).updateCancelStatus(anyLong(), anyLong(), anyInt());
        verify(service, never()).recalculateOrderSchedule(anyLong(), anyLong());
    }

    @Test
    void cancellationCallsExternalWorkThenConditionalDatabaseUpdate() {
        // 审批撤销路径用例：打开审批开关
        org.springframework.test.util.ReflectionTestUtils.setField(service, "workflowEnabled", true);
        doNothing().when(service).cancelApproval(anyLong(), anyLong(), anyLong());
        doNothing().when(service).recalculateOrderSchedule(anyLong(), anyLong());
        WaybillDO waybill = waybill(20, false, 1, 8001L);
        prepareWaybill(waybill);
        when(feeMapper.selectActivePayOrdersForUpdate(101L, 7L)).thenReturn(List.of());
        when(waybillMapper.updateCancelStatus(101L, 7L, 20)).thenReturn(1);

        service.modifyCancelStatus(101L);

        var order = inOrder(service, waybillMapper);
        order.verify(service).cancelApproval(8001L, 7L, 9001L);
        order.verify(waybillMapper).updateCancelStatus(101L, 7L, 20);
        order.verify(service).recalculateOrderSchedule(201L, 7L);
    }

    private void prepareWaybill(WaybillDO waybill) {
        lenient().when(waybillMapper.selectOperationWaybill(101L, 7L)).thenReturn(waybill);
        var order = new com.zeroone.star.j9.transport.order.entity.OrderDO();
        order.setOrderId(201L);
        order.setEnterpriseId(7L);
        order.setStatus(50);
        lenient().when(waybillMapper.selectOrderForUpdate(201L, 7L)).thenReturn(order);
        lenient().when(waybillMapper.selectWaybillForUpdate(101L, 7L)).thenReturn(waybill);
    }

    private static WaybillDO waybill(int status, boolean submittedReceive, Integer audit, Long flowId) {
        WaybillDO waybill = new WaybillDO();
        waybill.setWaybillId(101L);
        waybill.setOrderId(201L);
        waybill.setEnterpriseId(7L);
        waybill.setWaybillStatus(status);
        waybill.setSubmitReceiveFlag(submittedReceive);
        waybill.setAuditStatus(audit);
        waybill.setFlowInstanceId(flowId);
        return waybill;
    }

    private static PayOrderDO activeOrder() {
        PayOrderDO order = new PayOrderDO();
        order.setPayOrderType(0);
        order.setPayOrderStatus(10);
        return order;
    }

    private static void assertBusiness(String message, Runnable action) {
        assertThatThrownBy(action::run).isInstanceOf(BusinessException.class).hasMessageContaining(message)
                ;
    }
}
