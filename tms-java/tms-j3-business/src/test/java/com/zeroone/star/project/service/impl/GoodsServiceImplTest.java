package com.zeroone.star.project.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.goods.GoodsAddDTO;
import com.zeroone.star.project.entity.GoodsDO;
import com.zeroone.star.project.mapper.GoodsMapper;
import com.zeroone.star.project.query.j3.goods.GoodsQuery;
import com.zeroone.star.project.vo.j3.goods.GoodsVO;
import org.junit.jupiter.api.BeforeAll;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.ArgumentCaptor;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.test.util.ReflectionTestUtils;

import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;

import static org.assertj.core.api.Assertions.assertThat;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

/**
 * 货物服务单元测试：覆盖列表查询（条件+分页）与新增。
 */
@ExtendWith(MockitoExtension.class)
class GoodsServiceImplTest {

    @Mock
    private GoodsMapper goodsMapper;

    @Mock
    private UserHolder userHolder;

    @Mock
    private MsGoodsMapper msGoodsMapper;

    private GoodsServiceImpl goodsService;

    @BeforeEach
    void setUp() {
        goodsService = new GoodsServiceImpl();
        ReflectionTestUtils.setField(goodsService, "baseMapper", goodsMapper);
        ReflectionTestUtils.setField(goodsService, "userHolder", userHolder);
        ReflectionTestUtils.setField(goodsService, "msGoodsMapper", msGoodsMapper);
    }

    @BeforeAll
    static void initMybatisPlus() {
        com.baomidou.mybatisplus.core.MybatisConfiguration configuration = new com.baomidou.mybatisplus.core.MybatisConfiguration();
        org.apache.ibatis.builder.MapperBuilderAssistant assistant = new org.apache.ibatis.builder.MapperBuilderAssistant(configuration, "");
        com.baomidou.mybatisplus.core.metadata.TableInfoHelper.initTableInfo(assistant, GoodsDO.class);
    }

    // ==================== queryGoodsList ====================

    @Test
    void queryGoodsList_returnsPageData() {
        // 模拟数据库返回一条数据
        GoodsDO goods = new GoodsDO()
                .setGoodsId(1L).setGoodsName("家用电器").setGoodsType("普货").setSort(0)
                .setCreateUserName("张明").setCreateTime(LocalDateTime.now());
        Page<GoodsDO> page = new Page<>(1, 10);
        page.setRecords(List.of(goods));
        page.setTotal(1);

        when(userHolder.getCurrentUser()).thenReturn(null);
        when(goodsMapper.selectPage(any(), any())).thenReturn(page);

        GoodsQuery query = new GoodsQuery();
        query.setPageIndex(1);
        query.setPageSize(10);

        PageDTO<GoodsVO> result = goodsService.queryGoodsList(query);

        assertThat(result.getTotal()).isEqualTo(1);
        assertThat(result.getRows()).hasSize(1);
        assertThat(result.getRows().get(0).getGoodsName()).isEqualTo("家用电器");
        assertThat(result.getRows().get(0).getGoodsType()).isEqualTo("普货");
    }

    @Test
    void queryGoodsList_withEnterprise_addsEnterpriseFilter() {
        Page<GoodsDO> page = new Page<>(1, 10);
        page.setRecords(List.of());
        page.setTotal(0);
        when(goodsMapper.selectPage(any(), any())).thenReturn(page);

        UserDTO user = UserDTO.builder().id("1").username("张明").enterpriseId(100L).build();
        when(userHolder.getCurrentUser()).thenReturn(user);

        GoodsQuery query = new GoodsQuery();
        query.setPageIndex(1);
        query.setPageSize(10);
        goodsService.queryGoodsList(query);

        ArgumentCaptor<LambdaQueryWrapper<GoodsDO>> captor = ArgumentCaptor.forClass(LambdaQueryWrapper.class);
        verify(goodsMapper).selectPage(any(), captor.capture());
        assertThat(captor.getValue().getSqlSegment()).contains("enterprise_id");
    }

    @Test
    void queryGoodsList_withoutUser_skipsEnterpriseFilter() {
        Page<GoodsDO> page = new Page<>(1, 10);
        page.setRecords(List.of());
        page.setTotal(0);
        when(goodsMapper.selectPage(any(), any())).thenReturn(page);
        when(userHolder.getCurrentUser()).thenReturn(null);

        GoodsQuery query = new GoodsQuery();
        query.setPageIndex(1);
        query.setPageSize(10);
        goodsService.queryGoodsList(query);

        ArgumentCaptor<LambdaQueryWrapper<GoodsDO>> captor = ArgumentCaptor.forClass(LambdaQueryWrapper.class);
        verify(goodsMapper).selectPage(any(), captor.capture());
        assertThat(captor.getValue().getSqlSegment()).doesNotContain("enterprise_id");
    }

    @Test
    void queryGoodsList_withKeyword_addsLikeConditions() {
        Page<GoodsDO> page = new Page<>(1, 10);
        page.setRecords(List.of());
        page.setTotal(0);
        when(goodsMapper.selectPage(any(), any())).thenReturn(page);
        when(userHolder.getCurrentUser()).thenReturn(null);

        GoodsQuery query = new GoodsQuery();
        query.setPageIndex(1);
        query.setPageSize(10);
        query.setKeyword("电器");
        goodsService.queryGoodsList(query);

        ArgumentCaptor<LambdaQueryWrapper<GoodsDO>> captor = ArgumentCaptor.forClass(LambdaQueryWrapper.class);
        verify(goodsMapper).selectPage(any(), captor.capture());
        String sql = captor.getValue().getSqlSegment();
        assertThat(sql).contains("goods_name");
        assertThat(sql).contains("create_user_name");
    }

    @Test
    void queryGoodsList_withEmptyKeyword_noLikeConditions() {
        Page<GoodsDO> page = new Page<>(1, 10);
        page.setRecords(List.of());
        page.setTotal(0);
        when(goodsMapper.selectPage(any(), any())).thenReturn(page);
        when(userHolder.getCurrentUser()).thenReturn(null);

        GoodsQuery query = new GoodsQuery();
        query.setPageIndex(1);
        query.setPageSize(10);
        query.setKeyword("");
        goodsService.queryGoodsList(query);

        ArgumentCaptor<LambdaQueryWrapper<GoodsDO>> captor = ArgumentCaptor.forClass(LambdaQueryWrapper.class);
        verify(goodsMapper).selectPage(any(), captor.capture());
        assertThat(captor.getValue().getSqlSegment()).doesNotContain("goods_name");
    }

    @Test
    void queryGoodsList_withTimeRange_addsTimeConditions() {
        Page<GoodsDO> page = new Page<>(1, 10);
        page.setRecords(List.of());
        page.setTotal(0);
        when(goodsMapper.selectPage(any(), any())).thenReturn(page);
        when(userHolder.getCurrentUser()).thenReturn(null);

        GoodsQuery query = new GoodsQuery();
        query.setPageIndex(1);
        query.setPageSize(10);
        query.setCreateTimeBegin(LocalDate.of(2026, 3, 28));
        query.setCreateTimeEnd(LocalDate.of(2026, 3, 30));
        goodsService.queryGoodsList(query);

        ArgumentCaptor<LambdaQueryWrapper<GoodsDO>> captor = ArgumentCaptor.forClass(LambdaQueryWrapper.class);
        verify(goodsMapper).selectPage(any(), captor.capture());
        assertThat(captor.getValue().getSqlSegment()).contains("create_time");
    }

    // ==================== addGoods ====================

    @Test
    void addGoods_returnsGeneratedId() {
        UserDTO user = UserDTO.builder().id("1").username("张明").enterpriseId(100L).build();
        when(userHolder.getCurrentUser()).thenReturn(user);

        GoodsAddDTO dto = new GoodsAddDTO();
        dto.setGoodsName("家用电器");
        dto.setGoodsType("普货");
        dto.setSort(0);

        GoodsDO entity = new GoodsDO().setGoodsName("家用电器").setGoodsType("普货").setSort(0);
        when(msGoodsMapper.goodsAddDtoToGoods(dto)).thenReturn(entity);
        // 模拟 save -> insert，并回填雪花主键
        when(goodsMapper.insert(any(GoodsDO.class))).thenAnswer(inv -> {
            GoodsDO e = inv.getArgument(0);
            e.setGoodsId(123456789L);
            return 1;
        });

        Long id = goodsService.addGoods(dto);

        assertThat(id).isEqualTo(123456789L);
        assertThat(entity.getEnterpriseId()).isEqualTo(100L);
        assertThat(entity.getCreateUserId()).isEqualTo(1L);
        assertThat(entity.getCreateUserName()).isEqualTo("张明");
    }

    @Test
    void addGoods_nullUser_returnsNull() {
        when(userHolder.getCurrentUser()).thenReturn(null);
        GoodsAddDTO dto = new GoodsAddDTO();
        dto.setGoodsName("家用电器");
        dto.setGoodsType("普货");

        assertThat(goodsService.addGoods(dto)).isNull();
    }

    @Test
    void addGoods_nullEnterpriseId_returnsNull() {
        UserDTO user = UserDTO.builder().id("1").username("张明").build(); // enterpriseId 为 null
        when(userHolder.getCurrentUser()).thenReturn(user);
        GoodsAddDTO dto = new GoodsAddDTO();
        dto.setGoodsName("家用电器");
        dto.setGoodsType("普货");

        assertThat(goodsService.addGoods(dto)).isNull();
    }
}
