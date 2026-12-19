package com.zeroone.star.project.service.impl;

import com.baomidou.mybatisplus.core.MybatisConfiguration;
import com.baomidou.mybatisplus.extension.spring.MybatisSqlSessionFactoryBean;
import com.zeroone.star.project.dto.j3.goods.GoodsDTO;
import com.zeroone.star.project.entity.GoodsDO;
import com.zeroone.star.project.mapper.GoodsMapper;
import org.apache.ibatis.session.SqlSession;
import org.apache.ibatis.session.SqlSessionFactory;
import org.h2.jdbcx.JdbcDataSource;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.test.util.ReflectionTestUtils;

import java.time.LocalDateTime;
import java.util.List;
import java.util.Map;

import static org.assertj.core.api.Assertions.assertThat;
import static org.assertj.core.api.Assertions.assertThatThrownBy;

/**
 * 货物修改/删除功能的 H2 集成测试（不依赖外部 MySQL）。
 */
class GoodsServiceImplIntegrationTest {

    private static final LocalDateTime NOW = LocalDateTime.of(2026, 11, 25, 10, 0);

    private JdbcTemplate jdbcTemplate;
    private SqlSessionFactory sqlSessionFactory;

    @BeforeEach
    void setUp() throws Exception {
        JdbcDataSource dataSource = new JdbcDataSource();
        dataSource.setURL("jdbc:h2:mem:goods;MODE=MySQL;"
                + "DATABASE_TO_LOWER=TRUE;DB_CLOSE_DELAY=-1");
        dataSource.setUser("sa");
        dataSource.setPassword("");
        jdbcTemplate = new JdbcTemplate(dataSource);

        jdbcTemplate.execute("DROP ALL OBJECTS");
        jdbcTemplate.execute("""
                CREATE TABLE t_material_goods (
                    goods_id BIGINT PRIMARY KEY,
                    enterprise_id BIGINT,
                    goods_name VARCHAR(255) NOT NULL,
                    goods_type VARCHAR(200) NOT NULL,
                    sort INT NOT NULL DEFAULT 0,
                    deleted_flag TINYINT NOT NULL DEFAULT 0,
                    create_user_id BIGINT NOT NULL,
                    create_user_name VARCHAR(50) NOT NULL,
                    create_time DATETIME NOT NULL,
                    update_time DATETIME NOT NULL
                )
                """);

        MybatisConfiguration configuration = new MybatisConfiguration();
        configuration.setMapUnderscoreToCamelCase(true);
        configuration.addMapper(GoodsMapper.class);

        MybatisSqlSessionFactoryBean factoryBean = new MybatisSqlSessionFactoryBean();
        factoryBean.setDataSource(dataSource);
        factoryBean.setConfiguration(configuration);
        factoryBean.afterPropertiesSet();
        sqlSessionFactory = factoryBean.getObject();

        insertGoods(1L, "钢材", "金属", 1, 0);
        insertGoods(2L, "木材", "建材", 2, 0);
        insertGoods(3L, "已删除货物", "金属", 3, 1);
    }

    @Test
    void modifyUpdatesEditableFieldsAndKeepsCreateInfo() {
        try (SqlSession session = sqlSessionFactory.openSession(true)) {
            GoodsServiceImpl service = service(session);

            GoodsDTO dto = new GoodsDTO();
            dto.setGoodsId(1L);
            dto.setGoodsName("不锈钢");
            dto.setGoodsType("金属材料");
            dto.setSort(9);

            Long id = service.modifyGoods(dto);

            assertThat(id).isEqualTo(1L);
            Map<String, Object> row = jdbcTemplate.queryForMap(
                    "SELECT * FROM t_material_goods WHERE goods_id = 1");
            assertThat(row.get("goods_name")).isEqualTo("不锈钢");
            assertThat(row.get("goods_type")).isEqualTo("金属材料");
            assertThat(((Number) row.get("sort")).intValue()).isEqualTo(9);
            assertThat(((Number) row.get("create_user_id")).longValue()).isEqualTo(1001L);
            assertThat(row.get("create_user_name")).isEqualTo("张明");
            assertThat(((Number) row.get("deleted_flag")).intValue()).isZero();
        }
    }

    @Test
    void modifyRejectsUnknownOrDeletedGoods() {
        try (SqlSession session = sqlSessionFactory.openSession(true)) {
            GoodsServiceImpl service = service(session);

            GoodsDTO unknown = new GoodsDTO();
            unknown.setGoodsId(99L);
            unknown.setGoodsName("不存在");
            unknown.setGoodsType("金属");
            unknown.setSort(0);

            assertThatThrownBy(() -> service.modifyGoods(unknown))
                    .isInstanceOf(IllegalArgumentException.class)
                    .hasMessageContaining("不存在");

            GoodsDTO deleted = new GoodsDTO();
            deleted.setGoodsId(3L);
            deleted.setGoodsName("已删除");
            deleted.setGoodsType("金属");
            deleted.setSort(0);

            assertThatThrownBy(() -> service.modifyGoods(deleted))
                    .isInstanceOf(IllegalArgumentException.class)
                    .hasMessageContaining("不存在");
        }
    }

    @Test
    void removePerformsLogicalDeleteAndReturnsIds() {
        try (SqlSession session = sqlSessionFactory.openSession(true)) {
            GoodsServiceImpl service = service(session);

            List<Long> removed = service.removeGoods(List.of(1L, 2L, 2L));

            assertThat(removed).containsExactly(1L, 2L);
            assertThat(jdbcTemplate.queryForObject(
                    "SELECT COUNT(*) FROM t_material_goods WHERE deleted_flag = 0", Long.class))
                    .isZero();
            assertThat(jdbcTemplate.queryForObject(
                    "SELECT COUNT(*) FROM t_material_goods WHERE deleted_flag = 1", Long.class))
                    .isEqualTo(3L);

            GoodsMapper mapper = session.getMapper(GoodsMapper.class);
            assertThat(mapper.selectById(1L)).isNull();
            assertThat(mapper.selectById(2L)).isNull();
        }
    }

    @Test
    void removeRejectsEmptyOrPartiallyMissingIds() {
        try (SqlSession session = sqlSessionFactory.openSession(true)) {
            GoodsServiceImpl service = service(session);

            assertThatThrownBy(() -> service.removeGoods(List.of()))
                    .isInstanceOf(IllegalArgumentException.class)
                    .hasMessageContaining("请选择");

            assertThatThrownBy(() -> service.removeGoods(List.of(1L, 99L)))
                    .isInstanceOf(IllegalStateException.class)
                    .hasMessageContaining("不存在");

            // 校验失败时不应删除任何数据
            assertThat(jdbcTemplate.queryForObject(
                    "SELECT COUNT(*) FROM t_material_goods WHERE deleted_flag = 0", Long.class))
                    .isEqualTo(2L);
        }
    }

    private GoodsServiceImpl service(SqlSession session) {
        GoodsServiceImpl service = new GoodsServiceImpl();
        ReflectionTestUtils.setField(service, "baseMapper",
                session.getMapper(GoodsMapper.class));
        return service;
    }

    private void insertGoods(Long id, String name, String type, int sort, int deletedFlag) {
        jdbcTemplate.update("""
                        INSERT INTO t_material_goods
                        (goods_id, enterprise_id, goods_name, goods_type, sort,
                         deleted_flag, create_user_id, create_user_name,
                         create_time, update_time)
                        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
                        """,
                id, 1L, name, type, sort, deletedFlag, 1001L, "张明", NOW, NOW);
    }
}
