package com.zeroone.star.project.service.impl;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.costitem.CostItemAddDTO;
import com.zeroone.star.project.dto.j3.costitem.CostItemDTO;
import com.zeroone.star.project.entity.CostItemDO;
import com.zeroone.star.project.exception.CostItemBusinessException;
import com.zeroone.star.project.mapper.CostItemMapper;
import com.zeroone.star.project.query.j3.costitem.CostItemQuery;
import com.zeroone.star.project.vo.j3.costitem.CostItemVO;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.ArgumentCaptor;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.test.util.ReflectionTestUtils;

import java.time.LocalDateTime;
import java.util.List;

import static org.assertj.core.api.Assertions.assertThat;
import static org.assertj.core.api.Assertions.assertThatThrownBy;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.ArgumentMatchers.anyLong;
import static org.mockito.ArgumentMatchers.eq;
import static org.mockito.ArgumentMatchers.isNull;
import static org.mockito.Mockito.doAnswer;
import static org.mockito.Mockito.never;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

@ExtendWith(MockitoExtension.class)
class CostItemServiceImplTest {

    @Mock
    private CostItemMapper costItemMapper;

    @Mock
    private UserHolder userHolder;

    private CostItemServiceImpl costItemService;

    @BeforeEach
    void setUp() {
        costItemService = new CostItemServiceImpl(userHolder);
        ReflectionTestUtils.setField(costItemService, "baseMapper", costItemMapper);
    }

    @Test
    @SuppressWarnings("unchecked")
    void queryNormalizesConditionsAndCapsPageSize() {
        CostItemQuery query = new CostItemQuery();
        query.setName("  运费  ");
        query.setType(1);
        query.setCategory(10);
        query.setPageIndex(2);
        query.setPageSize(1000);
        CostItemDO row = new CostItemDO()
                .setCostItemId(11L)
                .setName("基础运费")
                .setSeq(1)
                .setType(1)
                .setCategory(10)
                .setRemark("测试备注")
                .setCreateUserName("张明")
                .setCreateTime(LocalDateTime.of(2026, 11, 20, 10, 0));
        Page<CostItemDO> dbPage = new Page<>(2, 100);
        dbPage.setTotal(1);
        dbPage.setRecords(List.of(row));
        when(costItemMapper.selectCostItemPage(any(), any())).thenReturn(dbPage);

        PageDTO<CostItemVO> result = costItemService.queryCostItemList(query);

        assertThat(result.getRows()).singleElement().satisfies(vo -> {
            assertThat(vo.getCostItemId()).isEqualTo(11L);
            assertThat(vo.getName()).isEqualTo("基础运费");
            assertThat(vo.getCreateUserName()).isEqualTo("张明");
            assertThat(vo.getCreateTime())
                    .isEqualTo(LocalDateTime.of(2026, 11, 20, 10, 0));
        });
        assertThat(result.getTotal()).isEqualTo(1L);
        ArgumentCaptor<Page<CostItemDO>> pageCaptor = ArgumentCaptor.forClass(Page.class);
        ArgumentCaptor<CostItemQuery> queryCaptor = ArgumentCaptor.forClass(CostItemQuery.class);
        verify(costItemMapper).selectCostItemPage(pageCaptor.capture(), queryCaptor.capture());
        assertThat(pageCaptor.getValue().getCurrent()).isEqualTo(2L);
        assertThat(pageCaptor.getValue().getSize()).isEqualTo(100L);
        assertThat(queryCaptor.getValue().getName()).isEqualTo("运费");
    }

    @Test
    void queryRejectsUnsupportedType() {
        CostItemQuery query = new CostItemQuery();
        query.setType(2);

        assertThatThrownBy(() -> costItemService.queryCostItemList(query))
                .isInstanceOf(CostItemBusinessException.class)
                .hasMessageContaining("费用类型");
    }

    @Test
    void queryEscapesLikeWildcards() {
        CostItemQuery query = new CostItemQuery();
        query.setName("100%_!折扣");
        Page<CostItemDO> dbPage = new Page<>(1, 10);
        dbPage.setRecords(List.of());
        when(costItemMapper.selectCostItemPage(any(), any())).thenReturn(dbPage);

        costItemService.queryCostItemList(query);

        ArgumentCaptor<CostItemQuery> queryCaptor = ArgumentCaptor.forClass(CostItemQuery.class);
        verify(costItemMapper).selectCostItemPage(any(), queryCaptor.capture());
        assertThat(queryCaptor.getValue().getName()).isEqualTo("100!%!_!!折扣");
    }

    @Test
    void queryRejectsTooLongName() {
        CostItemQuery query = new CostItemQuery();
        query.setName("a".repeat(101));

        assertThatThrownBy(() -> costItemService.queryCostItemList(query))
                .isInstanceOf(CostItemBusinessException.class)
                .hasMessageContaining("100");
    }

    @Test
    void addRejectsDuplicateInSameTypeAndCategory() {
        CostItemAddDTO dto = createAddDTO("基础运费", 1, 1);
        when(userHolder.getCurrentUser()).thenReturn(
                UserDTO.builder().id("1001").username("张明").build());
        when(costItemMapper.countDuplicate("基础运费", 1, 1, null)).thenReturn(1);

        assertThatThrownBy(() -> costItemService.addCostItem(dto))
                .isInstanceOf(CostItemBusinessException.class)
                .hasMessageContaining("名称已存在");
        verify(costItemMapper, never()).insert(any(CostItemDO.class));
    }

    @Test
    void addPersistsNormalizedFieldsAndCurrentUser() {
        CostItemAddDTO dto = createAddDTO("  基础运费  ", 1, 10);
        dto.setRemark("   ");
        when(costItemMapper.countDuplicate("基础运费", 1, 10, null)).thenReturn(0);
        when(userHolder.getCurrentUser()).thenReturn(
                UserDTO.builder().id("1001").username("张明").build());
        doAnswer(invocation -> {
            CostItemDO entity = invocation.getArgument(0);
            entity.setCostItemId(88L);
            return 1;
        }).when(costItemMapper).insert(any(CostItemDO.class));

        Long id = costItemService.addCostItem(dto);

        assertThat(id).isEqualTo(88L);
        ArgumentCaptor<CostItemDO> captor = ArgumentCaptor.forClass(CostItemDO.class);
        verify(costItemMapper).insert(captor.capture());
        CostItemDO saved = captor.getValue();
        assertThat(saved.getName()).isEqualTo("基础运费");
        assertThat(saved.getRemark()).isNull();
        assertThat(saved.getCreateUserId()).isEqualTo(1001L);
        assertThat(saved.getCreateUserName()).isEqualTo("张明");
        assertThat(saved.getDeletedFlag()).isZero();
        assertThat(saved.getCreateTime()).isNotNull();
        assertThat(saved.getUpdateTime()).isNotNull();
    }

    @Test
    void addRejectsMissingCurrentUser() {
        CostItemAddDTO dto = createAddDTO("基础运费", 1, 1);
        when(userHolder.getCurrentUser()).thenReturn(null);

        assertThatThrownBy(() -> costItemService.addCostItem(dto))
                .isInstanceOf(CostItemBusinessException.class)
                .hasMessageContaining("未登录");
    }

    @Test
    void addRejectsTooLongCurrentUserName() {
        CostItemAddDTO dto = createAddDTO("基础运费", 1, 1);
        when(userHolder.getCurrentUser()).thenReturn(
                UserDTO.builder().id("1001").username("名".repeat(51)).build());

        assertThatThrownBy(() -> costItemService.addCostItem(dto))
                .isInstanceOf(CostItemBusinessException.class)
                .hasMessageContaining("50");
        verify(costItemMapper, never()).insert(any(CostItemDO.class));
    }

    @Test
    void modifyRejectsMissingOrDeletedCostItem() {
        CostItemDTO dto = createModifyDTO(51L, "基础运费", 1, 1);
        when(costItemMapper.selectActiveByIdForUpdate(51L)).thenReturn(null);

        assertThatThrownBy(() -> costItemService.modifyCostItem(dto))
                .isInstanceOf(CostItemBusinessException.class)
                .hasMessageContaining("不存在");
    }

    @Test
    void modifyExcludesCurrentRecordWhenCheckingDuplicateName() {
        CostItemDTO dto = createModifyDTO(51L, "基础运费", 1, 1);
        when(costItemMapper.selectActiveByIdForUpdate(51L)).thenReturn(costItem(51L));
        when(costItemMapper.countDuplicate("基础运费", 1, 1, 51L)).thenReturn(1);

        assertThatThrownBy(() -> costItemService.modifyCostItem(dto))
                .isInstanceOf(CostItemBusinessException.class)
                .hasMessageContaining("名称已存在");
        verify(costItemMapper, never()).updateCostItem(any());
    }

    @Test
    void modifyUpdatesEditableFieldsOnly() {
        CostItemDTO dto = createModifyDTO(51L, "  修改后运费  ", 50, 100);
        dto.setRemark("  修改备注  ");
        when(costItemMapper.selectActiveByIdForUpdate(51L)).thenReturn(costItem(51L));
        when(costItemMapper.countDuplicate("修改后运费", 50, 100, 51L)).thenReturn(0);
        when(costItemMapper.updateCostItem(any(CostItemDO.class))).thenReturn(1);

        Long id = costItemService.modifyCostItem(dto);

        assertThat(id).isEqualTo(51L);
        ArgumentCaptor<CostItemDO> captor = ArgumentCaptor.forClass(CostItemDO.class);
        verify(costItemMapper).updateCostItem(captor.capture());
        CostItemDO update = captor.getValue();
        assertThat(update.getCostItemId()).isEqualTo(51L);
        assertThat(update.getName()).isEqualTo("修改后运费");
        assertThat(update.getRemark()).isEqualTo("修改备注");
        assertThat(update.getUpdateTime()).isNotNull();
    }

    @Test
    void removeDeduplicatesAndDeletesOnlyExistingRows() {
        when(costItemMapper.selectExistingIds(List.of(1L, 2L))).thenReturn(List.of(1L, 2L));
        when(costItemMapper.logicalDeleteByIds(eq(List.of(1L, 2L)), any(LocalDateTime.class)))
                .thenReturn(2);

        List<Long> removed = costItemService.removeCostItem(List.of(2L, 1L, 2L));

        assertThat(removed).containsExactly(1L, 2L);
    }

    @Test
    void removeReturnsEmptyWhenNoRowsAreDeletable() {
        when(costItemMapper.selectExistingIds(List.of(1L))).thenReturn(List.of());

        List<Long> removed = costItemService.removeCostItem(List.of(1L));

        assertThat(removed).isEmpty();
        verify(costItemMapper, never()).logicalDeleteByIds(any(), any());
    }

    @Test
    void removeRejectsTooManyIdentifiers() {
        List<Long> ids = java.util.stream.LongStream.rangeClosed(1, 101)
                .boxed()
                .toList();

        assertThatThrownBy(() -> costItemService.removeCostItem(ids))
                .isInstanceOf(CostItemBusinessException.class)
                .hasMessageContaining("100");
        verify(costItemMapper, never()).selectExistingIds(any());
    }

    private CostItemAddDTO createAddDTO(String name, int type, int category) {
        CostItemAddDTO dto = new CostItemAddDTO();
        dto.setName(name);
        dto.setSeq(1);
        dto.setType(type);
        dto.setCategory(category);
        return dto;
    }

    private CostItemDTO createModifyDTO(Long id, String name, int type, int category) {
        CostItemDTO dto = new CostItemDTO();
        dto.setCostItemId(id);
        dto.setName(name);
        dto.setSeq(1);
        dto.setType(type);
        dto.setCategory(category);
        return dto;
    }

    private CostItemDO costItem(Long id) {
        return new CostItemDO()
                .setCostItemId(id)
                .setName("原费用项目")
                .setSeq(1)
                .setType(1)
                .setCategory(1)
                .setDeletedFlag(0);
    }
}
