package com.zeroone.star.project.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.costitem.CostItemAddDTO;
import com.zeroone.star.project.dto.j3.costitem.CostItemDTO;
import com.zeroone.star.project.exception.CostItemBusinessException;
import com.zeroone.star.project.query.j3.costitem.CostItemQuery;
import com.zeroone.star.project.service.ICostItemService;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.costitem.CostItemVO;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.InjectMocks;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;

import java.util.List;

import static org.assertj.core.api.Assertions.assertThat;
import static org.mockito.Mockito.when;

@ExtendWith(MockitoExtension.class)
class CostItemControllerTest {

    @Mock
    private ICostItemService costItemService;

    @InjectMocks
    private CostItemController costItemController;

    @Test
    void queryWrapsServicePageInSuccessResponse() {
        CostItemQuery query = new CostItemQuery();
        PageDTO<CostItemVO> page = new PageDTO<>(1L, 10L, 1L, 1L, List.of(new CostItemVO()));
        when(costItemService.queryCostItemList(query)).thenReturn(page);

        JsonVO<PageDTO<CostItemVO>> response = costItemController.queryCostItemList(query);

        assertThat(response.getCode()).isEqualTo(10000);
        assertThat(response.getData()).isSameAs(page);
    }

    @Test
    void businessExceptionIsConvertedToFailureResponse() {
        JsonVO<Void> response = costItemController.handleBusinessException(
                new CostItemBusinessException("费用项目不存在"));

        assertThat(response.getCode()).isEqualTo(9999);
        assertThat(response.getMessage()).isEqualTo("费用项目不存在");
    }

    @Test
    void addWrapsReturnedIdentifierInSuccessResponse() {
        CostItemAddDTO dto = new CostItemAddDTO();
        when(costItemService.addCostItem(dto)).thenReturn(66L);

        JsonVO<Long> response = costItemController.addCostItem(dto);

        assertThat(response.getCode()).isEqualTo(10000);
        assertThat(response.getData()).isEqualTo(66L);
    }

    @Test
    void modifyWrapsReturnedIdentifierInSuccessResponse() {
        CostItemDTO dto = new CostItemDTO();
        when(costItemService.modifyCostItem(dto)).thenReturn(77L);

        JsonVO<Long> response = costItemController.modifyCostItem(dto);

        assertThat(response.getCode()).isEqualTo(10000);
        assertThat(response.getData()).isEqualTo(77L);
    }

    @Test
    void removeWrapsActualDeletedIdentifiersInSuccessResponse() {
        List<Long> ids = List.of(1L, 2L);
        when(costItemService.removeCostItem(ids)).thenReturn(ids);

        JsonVO<List<Long>> response = costItemController.removeCostItem(ids);

        assertThat(response.getCode()).isEqualTo(10000);
        assertThat(response.getData()).containsExactly(1L, 2L);
    }
}
