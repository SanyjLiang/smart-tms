package com.zeroone.star.project.mapper;

import com.baomidou.mybatisplus.annotation.DbType;
import com.baomidou.mybatisplus.core.MybatisConfiguration;
import com.baomidou.mybatisplus.extension.plugins.MybatisPlusInterceptor;
import com.baomidou.mybatisplus.extension.plugins.inner.PaginationInnerInterceptor;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.spring.MybatisSqlSessionFactoryBean;
import com.zeroone.star.project.entity.CostItemDO;
import com.zeroone.star.project.query.j3.costitem.CostItemQuery;
import org.apache.ibatis.session.SqlSession;
import org.apache.ibatis.session.SqlSessionFactory;
import org.h2.jdbcx.JdbcDataSource;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.springframework.core.io.Resource;
import org.springframework.core.io.support.PathMatchingResourcePatternResolver;
import org.springframework.jdbc.core.JdbcTemplate;

import java.io.InputStream;
import java.nio.charset.StandardCharsets;
import java.time.LocalDateTime;
import java.util.List;

import static org.assertj.core.api.Assertions.assertThat;

class CostItemMapperIntegrationTest {

    private static final LocalDateTime NOW = LocalDateTime.of(2026, 11, 24, 10, 0);

    private JdbcTemplate jdbcTemplate;
    private SqlSessionFactory sqlSessionFactory;

    @BeforeEach
    void setUp() throws Exception {
        JdbcDataSource dataSource = new JdbcDataSource();
        dataSource.setURL("jdbc:h2:mem:cost_item;MODE=MySQL;"
                + "DATABASE_TO_LOWER=TRUE;DB_CLOSE_DELAY=-1");
        dataSource.setUser("sa");
        dataSource.setPassword("");
        jdbcTemplate = new JdbcTemplate(dataSource);

        jdbcTemplate.execute("DROP ALL OBJECTS");
        jdbcTemplate.execute("""
                CREATE TABLE t_cost_item (
                    cost_item_id BIGINT PRIMARY KEY,
                    name VARCHAR(100) NOT NULL,
                    seq INT NOT NULL,
                    type TINYINT NOT NULL,
                    category TINYINT NOT NULL,
                    remark VARCHAR(1000),
                    deleted_flag INT NOT NULL DEFAULT 0,
                    create_time DATETIME NOT NULL,
                    update_time DATETIME NOT NULL,
                    create_user_id BIGINT NOT NULL,
                    create_user_name VARCHAR(50) NOT NULL
                )
                """);

        MybatisConfiguration configuration = new MybatisConfiguration();
        configuration.setMapUnderscoreToCamelCase(true);
        configuration.addMapper(CostItemMapper.class);

        MybatisPlusInterceptor interceptor = new MybatisPlusInterceptor();
        interceptor.addInnerInterceptor(new PaginationInnerInterceptor(DbType.H2));

        MybatisSqlSessionFactoryBean factoryBean = new MybatisSqlSessionFactoryBean();
        factoryBean.setDataSource(dataSource);
        factoryBean.setConfiguration(configuration);
        Resource[] mapperLocations = new PathMatchingResourcePatternResolver()
                .getResources("classpath*:mapper/TCostItemMapper.xml");
        factoryBean.setMapperLocations(mapperLocations);
        factoryBean.setPlugins(interceptor);
        factoryBean.afterPropertiesSet();
        sqlSessionFactory = factoryBean.getObject();

        insertCostItem(1L, "基础运费", 1, 1, 1, "普通货物", 0, "张明");
        insertCostItem(2L, "基础运费", 2, 50, 1, "应收项目", 0, "李敏");
        insertCostItem(3L, "异常处理费", 3, 1, 10, "异常费用", 0, "王强");
        insertCostItem(4L, "已删除运费", 4, 1, 1, null, 1, "赵刚");
        insertCostItem(5L, "100%折扣", 5, 50, 100, null, 0, "钱芳");
        insertCostItem(6L, "100X折扣", 6, 50, 100, null, 0, "孙杰");
    }

    @Test
    void queryAppliesCombinedFiltersPaginationAndLogicalDeletion() {
        try (SqlSession session = sqlSessionFactory.openSession()) {
            CostItemMapper mapper = session.getMapper(CostItemMapper.class);
            CostItemQuery query = new CostItemQuery();
            query.setName("运费");
            query.setType(1);
            query.setCategory(1);

            Page<CostItemDO> result = mapper.selectCostItemPage(new Page<>(1, 1), query);

            assertThat(result.getTotal()).isEqualTo(1L);
            assertThat(result.getRecords()).singleElement().satisfies(item -> {
                assertThat(item.getCostItemId()).isEqualTo(1L);
                assertThat(item.getName()).isEqualTo("基础运费");
            });

            query.setName(null);
            query.setType(null);
            Page<CostItemDO> categoryResult =
                    mapper.selectCostItemPage(new Page<>(1, 10), query);
            assertThat(categoryResult.getRecords())
                    .extracting(CostItemDO::getCostItemId)
                    .containsExactly(1L, 2L);
        }
    }

    @Test
    void duplicateCheckUsesTypeCategoryAndExcludeId() {
        try (SqlSession session = sqlSessionFactory.openSession()) {
            CostItemMapper mapper = session.getMapper(CostItemMapper.class);

            assertThat(mapper.countDuplicate("基础运费", 1, 1, null)).isEqualTo(1);
            assertThat(mapper.countDuplicate("基础运费", 50, 1, null)).isEqualTo(1);
            assertThat(mapper.countDuplicate("基础运费", 1, 10, null)).isZero();
            assertThat(mapper.countDuplicate("基础运费", 1, 1, 1L)).isZero();
            assertThat(mapper.countDuplicate("已删除运费", 1, 1, null)).isZero();
        }
    }

    @Test
    void queryTreatsEscapedWildcardsAsLiteralCharacters() {
        try (SqlSession session = sqlSessionFactory.openSession()) {
            CostItemMapper mapper = session.getMapper(CostItemMapper.class);
            CostItemQuery query = new CostItemQuery();
            query.setName("100!%折扣");

            Page<CostItemDO> result = mapper.selectCostItemPage(new Page<>(1, 10), query);

            assertThat(result.getRecords())
                    .extracting(CostItemDO::getCostItemId)
                    .containsExactly(5L);
        }
    }

    @Test
    void logicalDeleteAndUpdateOnlyTouchIntendedColumns() {
        LocalDateTime updateTime = NOW.plusHours(2);
        try (SqlSession session = sqlSessionFactory.openSession(true)) {
            CostItemMapper mapper = session.getMapper(CostItemMapper.class);
            assertThat(mapper.selectActiveByIdForUpdate(2L)).isNotNull();
            assertThat(mapper.selectExistingIds(List.of(1L, 4L, 99L)))
                    .containsExactly(1L);

            CostItemDO update = new CostItemDO()
                    .setCostItemId(2L)
                    .setName("修改后应收运费")
                    .setSeq(8)
                    .setType(50)
                    .setCategory(100)
                    .setRemark("更新备注")
                    .setUpdateTime(updateTime);
            assertThat(mapper.updateCostItem(update)).isEqualTo(1);

            CostItemDO updated = mapper.selectById(2L);
            assertThat(updated.getName()).isEqualTo("修改后应收运费");
            assertThat(updated.getCategory()).isEqualTo(100);
            assertThat(updated.getCreateUserId()).isEqualTo(1002L);
            assertThat(updated.getCreateUserName()).isEqualTo("李敏");
            assertThat(updated.getCreateTime()).isEqualTo(NOW);
            assertThat(updated.getUpdateTime()).isEqualTo(updateTime);

            assertThat(mapper.logicalDeleteByIds(List.of(1L), updateTime)).isEqualTo(1);
            assertThat(mapper.selectById(1L)).isNull();
            assertThat(mapper.selectById(2L)).isNotNull();
        }
    }

    @Test
    void mapperSqlUsesExplicitColumns() throws Exception {
        try (InputStream input = getClass().getClassLoader()
                .getResourceAsStream("mapper/TCostItemMapper.xml")) {
            assertThat(input).isNotNull();
            String xml = new String(input.readAllBytes(), StandardCharsets.UTF_8)
                    .toLowerCase();
            assertThat(xml).doesNotContain("select *");
            assertThat(xml).contains("escape '!'");
        }
    }

    private void insertCostItem(
            long id,
            String name,
            int seq,
            int type,
            int category,
            String remark,
            int deletedFlag,
            String createUserName) {
        jdbcTemplate.update("""
                        INSERT INTO t_cost_item (
                            cost_item_id, name, seq, type, category, remark,
                            deleted_flag, create_time, update_time,
                            create_user_id, create_user_name
                        ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
                        """,
                id, name, seq, type, category, remark, deletedFlag,
                NOW, NOW, 1000L + id, createUserName);
    }
}
