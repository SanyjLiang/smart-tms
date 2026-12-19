
package com.zeroone.star.project.service.impl;

import com.baomidou.mybatisplus.core.MybatisConfiguration;
import com.baomidou.mybatisplus.core.handlers.MetaObjectHandler;
import com.baomidou.mybatisplus.core.toolkit.GlobalConfigUtils;
import com.baomidou.mybatisplus.extension.plugins.MybatisPlusInterceptor;
import com.baomidou.mybatisplus.extension.spring.MybatisSqlSessionFactoryBean;
import com.fasterxml.jackson.databind.ObjectMapper;

import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.config.MyBatisInit;
import com.zeroone.star.project.controller.ContractTypeController;
import com.zeroone.star.project.dto.j3.contracttype.ContractTypeAddDTO;
import com.zeroone.star.project.dto.j3.contracttype.ContractTypeDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.query.j3.contracttype.ContractTypeQuery;
import com.zeroone.star.project.service.IContractTypeService;
import com.zeroone.star.project.vo.j3.contracttype.ContractTypeVO;

import org.apache.ibatis.session.SqlSessionFactory;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.condition.EnabledIfEnvironmentVariable;

import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Configuration;
import org.springframework.context.annotation.Import;
import org.springframework.core.io.ClassPathResource;
import org.springframework.http.MediaType;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.datasource.DriverManagerDataSource;
import org.springframework.jdbc.datasource.DataSourceTransactionManager;
import org.springframework.test.context.bean.override.mockito.MockitoBean;
import org.springframework.test.context.junit.jupiter.SpringJUnitConfig;
import org.springframework.test.web.servlet.MockMvc;
import org.springframework.test.web.servlet.setup.MockMvcBuilders;
import org.springframework.transaction.annotation.EnableTransactionManagement;

import javax.sql.DataSource;

import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.UUID;

import static org.assertj.core.api.Assertions.assertThat;
import static org.assertj.core.api.Assertions.assertThatThrownBy;
import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.delete;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.post;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.put;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

@SpringJUnitConfig(ContractTypeIntegrationTest.Config.class)
@EnabledIfEnvironmentVariable(
        named = "TMS_CT_TEST_RUN",
        matches = "true"
)
class ContractTypeIntegrationTest {

    @MockitoBean
    private UserHolder userHolder;

    @Autowired
    private DataSource dataSource;

    @Autowired
    private IContractTypeService service;

    private JdbcTemplate jdbcTemplate;

    // 只记录本测试创建的数据，避免误删原有测试数据
    private final List<Long> createdIds = new ArrayList<>();

    private String testUserId;

    @BeforeEach
    void setUp() {

        jdbcTemplate = new JdbcTemplate(dataSource);

        testUserId = System.getenv()
                .getOrDefault("TMS_CT_TEST_USER_ID", "1");

        // 模拟登录用户，不模拟数据库
        when(userHolder.getCurrentUser()).thenReturn(
                UserDTO.builder()
                        .id(testUserId)
                        .username("contract-type-integration-test")
                        .build()
        );
    }

    @AfterEach
    void cleanUp() {

        // 测试结束后，仅逻辑删除本次创建的测试数据
        for (Long id : createdIds) {
            jdbcTemplate.update(
                    "UPDATE t_contract_type " +
                            "SET deleted_flag = 1 " +
                            "WHERE contract_type_id = ?",
                    id
            );
        }
    }

    /**
     * 测试1：数据库连接及真实Mapper查询
     */
    @Test
    void testDatabaseConnection() {

        String database = jdbcTemplate.queryForObject(
                "SELECT DATABASE()",
                String.class
        );

        assertThat(database)
                .isEqualTo("zo_tms_contracttype_test");

        String engine = jdbcTemplate.queryForObject(
                "SELECT ENGINE FROM information_schema.TABLES " +
                        "WHERE TABLE_SCHEMA = DATABASE() " +
                        "AND TABLE_NAME = 't_contract_type'",
                String.class
        );

        assertThat(engine).isEqualToIgnoringCase("InnoDB");

        Integer count = jdbcTemplate.queryForObject(
                "SELECT COUNT(*) FROM t_contract_type " +
                        "WHERE deleted_flag = 0",
                Integer.class
        );

        assertThat(service.listContractTypeNames())
                .hasSize(count);
    }

    /**
     * 测试2：新增合同类型
     */
    @Test
    void testAddContractType() {

        String name = uniqueName("it-add");

        ContractTypeAddDTO dto = new ContractTypeAddDTO();

        dto.setName(" " + name + " ");
        dto.setSeq(10);
        dto.setRemark("新增集成测试");
        dto.setTemplateType(10);

        Long id = service.saveContractType(dto);

        createdIds.add(id);

        assertThat(id).isNotNull();

        Map<String, Object> row = jdbcTemplate.queryForMap(
                "SELECT * FROM t_contract_type " +
                        "WHERE contract_type_id = ?",
                id
        );

        // 名称应自动去除首尾空格
        assertThat(row.get("name")).isEqualTo(name);

        assertThat(((Number) row.get("seq")).intValue())
                .isEqualTo(10);

        assertThat(row.get("remark"))
                .isEqualTo("新增集成测试");

        assertThat(((Number) row.get("template_type")).intValue())
                .isEqualTo(10);

        assertThat(((Number) row.get("deleted_flag")).intValue())
                .isEqualTo(0);

        assertThat(((Number) row.get("create_user_id")).longValue())
                .isEqualTo(Long.parseLong(testUserId));

        assertThat(row.get("create_user_name"))
                .isEqualTo("contract-type-integration-test");

        assertThat(row.get("create_time")).isNotNull();
    }

    /**
     * 测试3：修改合同类型及清空可空字段
     */
    @Test
    void testModifyContractType() {

        Long id = createContractType(
                uniqueName("it-modify"),
                10,
                1,
                "修改前备注"
        );

        ContractTypeDTO dto = new ContractTypeDTO();

        dto.setContractTypeId(id);
        dto.setName(uniqueName("it-modified"));
        dto.setSeq(20);

        // 测试将原有非空字段清空
        dto.setRemark(null);
        dto.setTemplateId(null);
        dto.setTemplateType(5);

        Long result = service.updateContractType(dto);

        assertThat(result).isEqualTo(id);

        Map<String, Object> row = jdbcTemplate.queryForMap(
                "SELECT * FROM t_contract_type " +
                        "WHERE contract_type_id = ?",
                id
        );

        assertThat(row.get("name")).isEqualTo(dto.getName());

        assertThat(((Number) row.get("seq")).intValue())
                .isEqualTo(20);

        assertThat(row.get("remark")).isNull();

        assertThat(row.get("template_id")).isNull();

        assertThat(((Number) row.get("template_type")).intValue())
                .isEqualTo(5);
    }

    /**
     * 测试4：条件分页查询
     */
    @Test
    void testQueryContractTypePage() {

        String keyword = uniqueName("it-page");

        createContractType(keyword + "-a", 1, 5, "测试A");
        createContractType(keyword + "-b", 2, 5, "测试B");
        createContractType(keyword + "-c", 3, 10, "测试C");

        ContractTypeQuery query = new ContractTypeQuery();

        query.setKeyword(keyword);
        query.setTemplateType(5);

        query.setCreateTimeBegin(LocalDate.now().minusDays(1));
        query.setCreateTimeEnd(LocalDate.now().plusDays(1));

        query.setPageIndex(1L);
        query.setPageSize(1L);

        var page1 = service.listContractTypes(query);

        // 两条记录符合关键词和模板类型条件
        assertThat(page1.getTotal()).isEqualTo(2);

        // 每页只返回一条
        assertThat(page1.getRecords()).hasSize(1);

        // 查询第二页
        query.setPageIndex(2L);

        var page2 = service.listContractTypes(query);

        assertThat(page2.getTotal()).isEqualTo(2);
        assertThat(page2.getRecords()).hasSize(1);
    }

    @Test
    void includesBothEndsOfTheSelectedDay() {
        LocalDate day = LocalDate.of(2026, 1, 15);
        String keyword = uniqueName("it-day");
        Long first = createContractType(keyword + "-first", 1, 5, null);
        Long last = createContractType(keyword + "-last", 2, 5, null);
        Long before = createContractType(keyword + "-before", 3, 5, null);
        Long after = createContractType(keyword + "-after", 4, 5, null);
        setCreateTime(first, day.atStartOfDay());
        setCreateTime(last, day.atTime(23, 59, 59));
        setCreateTime(before, day.minusDays(1).atTime(23, 59, 59));
        setCreateTime(after, day.plusDays(1).atStartOfDay());

        ContractTypeQuery query = new ContractTypeQuery();
        query.setKeyword(keyword);
        query.setTemplateType(5);
        query.setCreateTimeBegin(day);
        query.setCreateTimeEnd(day);

        var page = service.listContractTypes(query);
        assertThat(page.getTotal()).isEqualTo(2);
        assertThat(page.getRecords()).extracting(ContractTypeVO::getContractTypeId)
                .containsExactly(first, last);
    }

    @Test
    void completesContractTypeWorkflowThroughHttp() throws Exception {
        MockMvc mvc = MockMvcBuilders.standaloneSetup(new ContractTypeController(service)).build();
        String base = "/contract-type";
        String originalName = uniqueName("it-http");
        String updatedName = originalName + "-updated";

        var added = mvc.perform(post(base + "/add-contract-type")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("""
                                {"name":"%s","seq":1,"templateType":5}
                                """.formatted(originalName)))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.SUCCESS.getCode()))
                .andReturn();
        long id = new ObjectMapper().readTree(added.getResponse().getContentAsByteArray()).path("data").asLong();
        assertThat(id).isPositive();
        createdIds.add(id);

        mvc.perform(put(base + "/modify-contract-type")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("""
                                {"contractTypeId":%d,"name":"%s","seq":2,"templateType":10}
                                """.formatted(id, updatedName)))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.SUCCESS.getCode()));

        mvc.perform(get(base + "/query-list").param("keyword", originalName).param("templateType", "10"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.data.total").value(1))
                .andExpect(jsonPath("$.data.rows[0].name").value(updatedName))
                .andExpect(jsonPath("$.data.rows[0].seq").value(2));

        mvc.perform(delete(base + "/remove-contract-type").param("ids", Long.toString(id)))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.SUCCESS.getCode()));

        mvc.perform(get(base + "/query-list").param("keyword", originalName))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.data.total").value(0));
    }

    /**
     * 测试5：批量逻辑删除及重复ID处理
     */
    @Test
    void testRemoveContractType() {

        Long id = createContractType(
                uniqueName("it-delete"),
                1,
                5,
                "待删除数据"
        );

        // 故意传入重复ID，验证去重逻辑
        List<Long> result = service.removeContractType(
                List.of(id, id)
        );

        assertThat(result).containsExactly(id);

        Integer deletedFlag = jdbcTemplate.queryForObject(
                "SELECT deleted_flag FROM t_contract_type " +
                        "WHERE contract_type_id = ?",
                Integer.class,
                id
        );

        assertThat(deletedFlag).isEqualTo(1);

        // 逻辑删除后，正常查询不应再查到
        Integer activeCount = jdbcTemplate.queryForObject(
                "SELECT COUNT(*) FROM t_contract_type " +
                        "WHERE contract_type_id = ? " +
                        "AND deleted_flag = 0",
                Integer.class,
                id
        );

        assertThat(activeCount).isZero();
    }

    /**
     * 测试6：批量删除失败时事务回滚
     */
    @Test
    void testBatchRemoveRollback() {

        Long id = createContractType(
                uniqueName("it-rollback"),
                1,
                5,
                "事务回滚测试"
        );

        // Long.MAX_VALUE 在测试数据中应不存在
        Long missingId = Long.MAX_VALUE;

        assertThatThrownBy(() ->
                service.removeContractType(
                        List.of(id, missingId)
                )
        ).isInstanceOf(IllegalStateException.class);

        // 如果事务生效，前面成功执行的逻辑删除也应该回滚
        Integer deletedFlag = jdbcTemplate.queryForObject(
                "SELECT deleted_flag FROM t_contract_type " +
                        "WHERE contract_type_id = ?",
                Integer.class,
                id
        );

        assertThat(deletedFlag).isEqualTo(0);
    }

    /**
     * 创建真实测试数据
     */
    private Long createContractType(
            String name,
            Integer seq,
            Integer templateType,
            String remark) {

        ContractTypeAddDTO dto = new ContractTypeAddDTO();

        dto.setName(name);
        dto.setSeq(seq);
        dto.setTemplateType(templateType);
        dto.setRemark(remark);

        Long id = service.saveContractType(dto);

        createdIds.add(id);

        return id;
    }

    private void setCreateTime(Long id, LocalDateTime time) {
        jdbcTemplate.update("UPDATE t_contract_type SET create_time = ? WHERE contract_type_id = ?", time, id);
    }

    /**
     * 生成不重复的测试名称
     */
    private String uniqueName(String prefix) {

        return prefix + "-" +
                UUID.randomUUID().toString().substring(0, 8);
    }

    /**
     * 测试环境配置
     */
    @Configuration
    @EnableTransactionManagement
    @Import({
            MyBatisInit.class,
            ContractTypeServiceImpl.class
    })
    static class Config {

        @Bean
        DataSource dataSource() {

            DriverManagerDataSource ds =
                    new DriverManagerDataSource();

            ds.setDriverClassName(
                    "com.mysql.cj.jdbc.Driver"
            );

            int port = Integer.parseInt(
                    System.getenv("TMS_CT_TEST_PORT")
            );

            ds.setUrl(
                    "jdbc:mysql://127.0.0.1:" +
                            port +
                            "/zo_tms_contracttype_test"
            );

            ds.setUsername(
                    System.getenv("TMS_CT_TEST_USER")
            );

            ds.setPassword(
                    System.getenv("TMS_CT_TEST_PASSWORD")
            );

            return ds;
        }

        @Bean
        SqlSessionFactory sqlSessionFactory(
                DataSource dataSource,
                MybatisPlusInterceptor interceptor,
                MetaObjectHandler handler) throws Exception {

            MybatisSqlSessionFactoryBean factory =
                    new MybatisSqlSessionFactoryBean();

            factory.setDataSource(dataSource);

            factory.setConfiguration(
                    new MybatisConfiguration()
            );

            factory.setMapperLocations(
                    new ClassPathResource(
                            "mapper/TContractTypeMapper.xml"
                    )
            );

            factory.setPlugins(interceptor);

            var globalConfig =
                    GlobalConfigUtils.defaults();

            globalConfig.setMetaObjectHandler(handler);

            factory.setGlobalConfig(globalConfig);

            return factory.getObject();
        }

        @Bean
        DataSourceTransactionManager transactionManager(
                DataSource dataSource) {

            return new DataSourceTransactionManager(dataSource);
        }
    }
}
