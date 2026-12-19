package com.zeroone.star.j9.transport.waybill;

import com.zeroone.star.j9.transport.waybill.service.WaybillFeeService;
import com.zeroone.star.j9.transport.waybill.service.WaybillService;
import com.zeroone.star.project.dto.j9.waybill.WaybillCashSettleDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillCostDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillOilCardSettleDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.project.exception.GlobalExceptionHandler;
import com.zeroone.star.project.vo.JsonVO;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.test.util.ReflectionTestUtils;
import org.springframework.test.web.servlet.MockMvc;
import org.springframework.test.web.servlet.setup.MockMvcBuilders;
import org.springframework.http.MediaType;

import static org.assertj.core.api.Assertions.assertThat;
import static org.assertj.core.api.Assertions.assertThatThrownBy;
import static org.mockito.Mockito.*;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.*;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.*;

@ExtendWith(MockitoExtension.class)
class WaybillServiceControllerTest {

    @Mock private WaybillFeeService feeService;
    @Mock private WaybillService waybillService;
    @Mock private com.zeroone.star.project.components.user.UserHolder userHolder;

    private WaybillFeeController feeController;
    private WaybillController waybillController;
    private MockMvc mvc;

    @BeforeEach
    void setUp() {
        feeController = new WaybillFeeController();
        ReflectionTestUtils.setField(feeController, "waybillFeeService", feeService);
        waybillController = new WaybillController(waybillService);
        ReflectionTestUtils.setField(waybillController, "waybillService", waybillService);
        mvc = MockMvcBuilders.standaloneSetup(feeController, waybillController)
                .setControllerAdvice(new GlobalExceptionHandler((message, status) ->
                        JsonVO.create(null, status.getCode(), message))).build();
    }

    @Test
    void delegatesTheFourEndpointsAndReturnsSuccessOnlyAfterServiceReturns() {
        assertThat(feeController.modifyCost(new WaybillCostDTO()).getCode()).isEqualTo(10000);
        assertThat(feeController.addCashSettlement(new WaybillCashSettleDTO()).getCode()).isEqualTo(10000);
        assertThat(feeController.addOilCardSettlement(new WaybillOilCardSettleDTO()).getCode()).isEqualTo(10000);
        assertThat(waybillController.modifyCancelStatus(101L).getCode()).isEqualTo(10000);

        verify(feeService).modifyCost(any(WaybillCostDTO.class));
        verify(feeService).addCashSettlement(any(WaybillCashSettleDTO.class));
        verify(feeService).addOilCardSettlement(any(WaybillOilCardSettleDTO.class));
        verify(waybillService).modifyCancelStatus(101L);
    }

    @Test
    void mapsExpectedServiceFailuresToTheirResultCodes() throws Exception {
        doThrow(new BusinessException(ResultStatus.FAIL, "运单不存在或无权访问"))
                .when(feeService).modifyCost(any(WaybillCostDTO.class));
        mvc.perform(put("/waybill/modify-cost").contentType(MediaType.APPLICATION_JSON).content("""
                {"waybillId":101,"costItemList":[{"waybillCostId":401,"costAmount":100}],
                 "receiveCostItemList":[{"waybillReceiveCostId":501,"costAmount":200}]}
                """))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.FAIL.getCode()))
                .andExpect(jsonPath("$.message").value("运单不存在或无权访问"));
    }

    @Test
    void preservesAuthenticationAndUnimplementedCodesForBothControllers() throws Exception {
        for (ResultStatus expected : new ResultStatus[]{ResultStatus.FAIL, ResultStatus.UNAUTHORIZED, ResultStatus.API_UN_IMPL}) {
            BusinessException failure = new BusinessException(expected, "业务拒绝");
            doThrow(failure).when(feeService).addCashSettlement(any());
            doThrow(failure).when(feeService).addOilCardSettlement(any());
            doThrow(failure).when(waybillService).modifyCancelStatus(101L);
            mvc.perform(post("/waybill/add-cash-settlement").contentType(MediaType.APPLICATION_JSON)
                            .content("{\"waybillId\":101,\"bankId\":801}"))
                    .andExpect(jsonPath("$.code").value(expected.getCode()));
            mvc.perform(post("/waybill/add-oil-card-settlement").contentType(MediaType.APPLICATION_JSON)
                            .content("{\"waybillId\":101,\"oilCardId\":1001}"))
                    .andExpect(jsonPath("$.code").value(expected.getCode()));
            mvc.perform(put("/waybill/modify-cancel-status/101"))
                    .andExpect(jsonPath("$.code").value(expected.getCode()));
            assertThatThrownBy(() -> waybillController.modifyCancelStatus(101L)).isSameAs(failure);
        }
    }

    @Test
    void dtoAndPathValidationRemainUnchanged() throws Exception {
        mvc.perform(post("/waybill/add-cash-settlement").contentType(MediaType.APPLICATION_JSON).content("{}"))
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
        mvc.perform(put("/waybill/modify-cancel-status/0"))
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
        verifyNoInteractions(feeService, waybillService);
    }

    @Test
    void unexpectedFailuresContinueToTheGlobalHandler() {
        doThrow(new IllegalStateException("unexpected")).when(feeService).modifyCost(any());
        doThrow(new IllegalStateException("unexpected")).when(waybillService).modifyCancelStatus(101L);
        assertThatThrownBy(() -> feeController.modifyCost(new WaybillCostDTO()))
                .isInstanceOf(IllegalStateException.class).hasMessage("unexpected");
        assertThatThrownBy(() -> waybillController.modifyCancelStatus(101L))
                .isInstanceOf(IllegalStateException.class).hasMessage("unexpected");
    }
}
