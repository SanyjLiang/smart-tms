package com.zeroone.star.project.service.impl;

import com.baomidou.mybatisplus.annotation.DbType;
import com.baomidou.mybatisplus.core.MybatisConfiguration;
import com.baomidou.mybatisplus.core.toolkit.GlobalConfigUtils;
import com.baomidou.mybatisplus.extension.plugins.MybatisPlusInterceptor;
import com.baomidou.mybatisplus.extension.plugins.inner.PaginationInnerInterceptor;
import com.baomidou.mybatisplus.extension.spring.MybatisSqlSessionFactoryBean;
import com.zeroone.star.project.config.MyBatisInit;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.businesstype.BusinessTypeAddDTO;
import com.zeroone.star.project.dto.j3.cabinet.CabinetAddDTO;
import com.zeroone.star.project.dto.j3.contracttemplate.ContractTemplateAddDTO;
import com.zeroone.star.project.dto.j3.contracttemplate.ContractTemplateDTO;
import com.zeroone.star.project.dto.j3.customsbroker.CustomsBrokerAddDTO;
import com.zeroone.star.project.dto.j3.customsbroker.CustomsBrokerDTO;
import com.zeroone.star.project.dto.j3.yard.YardAddDTO;
import com.zeroone.star.project.mapper.BusinessTypeMapper;
import com.zeroone.star.project.mapper.CabinetMapper;
import com.zeroone.star.project.mapper.ContractTemplateMapper;
import com.zeroone.star.project.mapper.CustomsBrokerMapper;
import com.zeroone.star.project.mapper.YardMapper;
import com.zeroone.star.project.query.j3.businesstype.BusinessTypeQuery;
import com.zeroone.star.project.query.j3.contracttemplate.ContractTemplateQuery;
import com.zeroone.star.project.query.j3.yard.YardQuery;
import com.zeroone.star.project.vo.j3.businesstype.BusinessTypeVO;
import com.zeroone.star.project.vo.j3.cabinet.CabinetNameVO;
import com.zeroone.star.project.vo.j3.contracttemplate.ContractTemplateVO;
import com.zeroone.star.project.vo.j3.yard.YardVO;
import org.apache.ibatis.session.SqlSession;
import org.apache.ibatis.session.SqlSessionFactory;
import org.h2.jdbcx.JdbcDataSource;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.springframework.core.io.support.PathMatchingResourcePatternResolver;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.test.util.ReflectionTestUtils;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;

import static org.assertj.core.api.Assertions.assertThat;
import static org.assertj.core.api.Assertions.assertThatThrownBy;

/**
 * 针对 tms-j3-business 核心业务修复的 H2 回归集成测试。
 */
class BusinessMaterialBugfixRegressionTest {

    private JdbcTemplate jdbcTemplate;
    private SqlSessionFactory sqlSessionFactory;

    @BeforeEach
    void setUp() throws Exception {
        JdbcDataSource dataSource = new JdbcDataSource();
        dataSource.setURL("jdbc:h2:mem:j3_regression;MODE=MySQL;DATABASE_TO_LOWER=TRUE;DB_CLOSE_DELAY=-1");
        dataSource.setUser("sa");
        dataSource.setPassword("");
        jdbcTemplate = new JdbcTemplate(dataSource);

        jdbcTemplate.execute("DROP ALL OBJECTS");
        jdbcTemplate.execute("""
                CREATE TABLE t_material_business_type (
                    business_type_id BIGINT PRIMARY KEY,
                    business_type_name VARCHAR(255) NOT NULL,
                    business_type_code VARCHAR(255) NOT NULL,
                    enterprise_id BIGINT,
                    trip_type TINYINT NOT NULL,
                    default_flag TINYINT NOT NULL,
                    disabled_flag TINYINT NOT NULL DEFAULT 0,
                    deleted_flag TINYINT NOT NULL DEFAULT 0,
                    create_user_id BIGINT NOT NULL,
                    create_user_name VARCHAR(50) NOT NULL,
                    create_time DATETIME NOT NULL,
                    update_time DATETIME NOT NULL
                );
                CREATE TABLE t_material_cabinet (
                    cabinet_id BIGINT PRIMARY KEY,
                    cabinet_name VARCHAR(255) NOT NULL,
                    enterprise_id BIGINT,
                    tare DECIMAL(10,2) NOT NULL,
                    default_flag TINYINT NOT NULL,
                    disabled_flag TINYINT NOT NULL DEFAULT 0,
                    deleted_flag TINYINT NOT NULL DEFAULT 0,
                    create_user_id BIGINT NOT NULL,
                    create_user_name VARCHAR(50),
                    create_time DATETIME NOT NULL,
                    update_time DATETIME NOT NULL
                );
                CREATE TABLE t_material_customs_broker (
                    customs_broker_id BIGINT PRIMARY KEY,
                    customs_broker_short_name VARCHAR(255) NOT NULL,
                    customs_broker_code VARCHAR(255) NOT NULL,
                    customs_broker_name VARCHAR(255),
                    province VARCHAR(100),
                    province_name VARCHAR(100),
                    city VARCHAR(100),
                    city_name VARCHAR(100),
                    district VARCHAR(100),
                    district_name VARCHAR(100),
                    address VARCHAR(255),
                    contact VARCHAR(100),
                    contact_phone VARCHAR(100),
                    remark VARCHAR(500),
                    disabled_flag TINYINT NOT NULL DEFAULT 0,
                    deleted_flag TINYINT NOT NULL DEFAULT 0,
                    create_user_id BIGINT NOT NULL,
                    create_user_name VARCHAR(50) NOT NULL,
                    create_time DATETIME NOT NULL,
                    update_time DATETIME NOT NULL
                );
                CREATE TABLE t_contract_template (
                    template_id BIGINT PRIMARY KEY,
                    template_name VARCHAR(100) NOT NULL,
                    template_content LONGTEXT NOT NULL,
                    disable_flag TINYINT NOT NULL DEFAULT 0,
                    update_time DATETIME NOT NULL,
                    create_time DATETIME NOT NULL
                );
                CREATE TABLE t_contract_type (
                    contract_type_id BIGINT PRIMARY KEY,
                    template_id BIGINT,
                    deleted_flag INT NOT NULL DEFAULT 0
                );
                CREATE TABLE t_contract (
                    contract_id BIGINT PRIMARY KEY,
                    template_id BIGINT,
                    deleted_flag TINYINT NOT NULL DEFAULT 0
                );
                CREATE TABLE t_order (
                    order_id BIGINT PRIMARY KEY,
                    container_business_type_id BIGINT,
                    cabinet_id BIGINT,
                    deleted_flag TINYINT NOT NULL DEFAULT 0
                );
                CREATE TABLE t_material_yard (
                    yard_id BIGINT PRIMARY KEY,
                    enterprise_id BIGINT,
                    yard_name VARCHAR(255) NOT NULL,
                    yard_code VARCHAR(255) NOT NULL,
                    province VARCHAR(100) NOT NULL,
                    province_name VARCHAR(100) NOT NULL,
                    city VARCHAR(100) NOT NULL,
                    city_name VARCHAR(100) NOT NULL,
                    district VARCHAR(100) NOT NULL,
                    district_name VARCHAR(100) NOT NULL,
                    address VARCHAR(255),
                    contact VARCHAR(100) NOT NULL,
                    contact_phone VARCHAR(100) NOT NULL,
                    disabled_flag TINYINT NOT NULL DEFAULT 0,
                    deleted_flag TINYINT NOT NULL DEFAULT 0,
                    create_user_id BIGINT NOT NULL,
                    create_user_name VARCHAR(50) NOT NULL,
                    create_time DATETIME NOT NULL,
                    update_time DATETIME NOT NULL
                );
                """);

        MybatisConfiguration configuration = new MybatisConfiguration();
        configuration.setMapUnderscoreToCamelCase(true);
        configuration.addMapper(BusinessTypeMapper.class);
        configuration.addMapper(CabinetMapper.class);
        configuration.addMapper(CustomsBrokerMapper.class);
        configuration.addMapper(ContractTemplateMapper.class);
        configuration.addMapper(YardMapper.class);

        MybatisPlusInterceptor interceptor = new MybatisPlusInterceptor();
        interceptor.addInnerInterceptor(new PaginationInnerInterceptor(DbType.H2));

        var globalConfig = GlobalConfigUtils.defaults();
        globalConfig.setMetaObjectHandler(new MyBatisInit().metaObjectHandler());

        MybatisSqlSessionFactoryBean factoryBean = new MybatisSqlSessionFactoryBean();
        factoryBean.setDataSource(dataSource);
        factoryBean.setConfiguration(configuration);
        factoryBean.setPlugins(interceptor);
        factoryBean.setGlobalConfig(globalConfig);
        factoryBean.setMapperLocations(new PathMatchingResourcePatternResolver()
                .getResources("classpath*:mapper/*.xml"));
        factoryBean.afterPropertiesSet();
        sqlSessionFactory = factoryBean.getObject();
    }

    @Test
    void businessTypeAddPopulatesAuditColumnsMutuallyExcludesDefaultAndChecksOrderRefs() {
        try (SqlSession session = sqlSessionFactory.openSession(true)) {
            BusinessTypeServiceImpl service = new BusinessTypeServiceImpl();
            ReflectionTestUtils.setField(service, "baseMapper", session.getMapper(BusinessTypeMapper.class));

            // 空列表分页 rows 不应为 null
            PageDTO<BusinessTypeVO> emptyPage = service.pageList(new BusinessTypeQuery());
            assertThat(emptyPage.getRows()).isNotNull().isEmpty();

            BusinessTypeAddDTO first = new BusinessTypeAddDTO();
            first.setBusinessTypeName("出口海运");
            first.setBusinessTypeCode("EXP_SEA");
            first.setTripType(1);
            first.setDefaultFlag(1);
            Long id1 = service.add(first);

            BusinessTypeAddDTO second = new BusinessTypeAddDTO();
            second.setBusinessTypeName("进口海运");
            second.setBusinessTypeCode("IMP_SEA");
            second.setTripType(2);
            second.setDefaultFlag(1);
            Long id2 = service.add(second);

            // 新默认项应自动将旧默认项置为 0
            assertThat(jdbcTemplate.queryForObject(
                    "SELECT default_flag FROM t_material_business_type WHERE business_type_id = ?",
                    Integer.class, id1)).isZero();
            assertThat(jdbcTemplate.queryForObject(
                    "SELECT default_flag FROM t_material_business_type WHERE business_type_id = ?",
                    Integer.class, id2)).isEqualTo(1);

            // 被未删除订单引用时禁止删除
            jdbcTemplate.update(
                    "INSERT INTO t_order(order_id, container_business_type_id, deleted_flag) VALUES (1, ?, 0)", id1);
            assertThatThrownBy(() -> service.remove(List.of(id1)))
                    .isInstanceOf(IllegalStateException.class)
                    .hasMessageContaining("已被订单引用");
        }
    }

    @Test
    void cabinetQueryNamesExcludesDisabledAndValidatesTare() {
        try (SqlSession session = sqlSessionFactory.openSession(true)) {
            CabinetServiceImpl service = new CabinetServiceImpl();
            ReflectionTestUtils.setField(service, "baseMapper", session.getMapper(CabinetMapper.class));

            CabinetAddDTO active = new CabinetAddDTO();
            active.setCabinetName("40HQ");
            active.setTare(new BigDecimal("3800.00"));
            active.setDefaultFlag(1);
            active.setDisabledFlag(0);
            service.addCabinet(active);

            CabinetAddDTO disabled = new CabinetAddDTO();
            disabled.setCabinetName("20GP");
            disabled.setTare(new BigDecimal("2200.00"));
            disabled.setDefaultFlag(0);
            disabled.setDisabledFlag(1);
            service.addCabinet(disabled);

            List<CabinetNameVO> names = service.queryCabinetList();
            assertThat(names).extracting(CabinetNameVO::getCabinetName).containsExactly("40HQ");

            CabinetAddDTO negativeTare = new CabinetAddDTO();
            negativeTare.setCabinetName("45HQ");
            negativeTare.setTare(new BigDecimal("-1"));
            negativeTare.setDefaultFlag(0);
            assertThatThrownBy(() -> service.addCabinet(negativeTare))
                    .isInstanceOf(IllegalArgumentException.class)
                    .hasMessageContaining("皮重");
        }
    }

    @Test
    void customsBrokerPerformsLogicalDeleteAndChecksModifyDuplicateCode() {
        try (SqlSession session = sqlSessionFactory.openSession(true)) {
            CustomsBrokerServiceImpl service = new CustomsBrokerServiceImpl();
            ReflectionTestUtils.setField(service, "baseMapper", session.getMapper(CustomsBrokerMapper.class));

            CustomsBrokerAddDTO first = new CustomsBrokerAddDTO();
            first.setCustomsBrokerShortName("中外运");
            first.setCustomsBrokerCode("CB001");
            Long id1 = service.addCustomsBroker(first);

            CustomsBrokerAddDTO second = new CustomsBrokerAddDTO();
            second.setCustomsBrokerShortName("远洋报关");
            second.setCustomsBrokerCode("CB002");
            Long id2 = service.addCustomsBroker(second);

            // 修改为已存在的其他报关行编号应被拦截
            CustomsBrokerDTO dupDto = new CustomsBrokerDTO();
            dupDto.setCustomsBrokerId(id2);
            dupDto.setCustomsBrokerShortName("远洋报关");
            dupDto.setCustomsBrokerCode("CB001");
            assertThatThrownBy(() -> service.modifyCustomsBroker(dupDto))
                    .isInstanceOf(IllegalArgumentException.class)
                    .hasMessageContaining("已存在");

            // 删除应为逻辑删除（表内物理记录仍在且 deleted_flag = 1）
            service.removeCustomsBroker(List.of(id1));
            Integer deletedFlag = jdbcTemplate.queryForObject(
                    "SELECT deleted_flag FROM t_material_customs_broker WHERE customs_broker_id = ?",
                    Integer.class, id1);
            assertThat(deletedFlag).isEqualTo(1);
        }
    }

    @Test
    void contractTemplateReturnsContentProtectsNullDisableFlagAndBlocksReferencedDelete() {
        try (SqlSession session = sqlSessionFactory.openSession(true)) {
            ContractTemplateServiceImpl service = new ContractTemplateServiceImpl();
            ReflectionTestUtils.setField(service, "baseMapper", session.getMapper(ContractTemplateMapper.class));

            ContractTemplateAddDTO add = new ContractTemplateAddDTO();
            add.setTemplateName("标准运输模板");
            add.setTemplateContent("甲方：{{a}}");
            add.setDisableFlag(0);
            Long id = service.addTemplate(add);

            // 列表应返回 templateContent
            PageDTO<ContractTemplateVO> page = service.pageTemplates(new ContractTemplateQuery());
            assertThat(page.getRows()).singleElement()
                    .extracting(ContractTemplateVO::getTemplateContent)
                    .isEqualTo("甲方：{{a}}");

            // 修改时传 null 的 disableFlag 不应触发非空列报错
            ContractTemplateDTO modify = new ContractTemplateDTO();
            modify.setTemplateId(id);
            modify.setTemplateName("标准运输模板V2");
            modify.setTemplateContent("甲方：{{b}}");
            modify.setDisableFlag(null);
            assertThat(service.modifyTemplate(modify)).isTrue();

            // 被合同类型引用时禁止删除
            jdbcTemplate.update(
                    "INSERT INTO t_contract_type(contract_type_id, template_id, deleted_flag) VALUES (1, ?, 0)", id);
            assertThatThrownBy(() -> service.removeTemplates(List.of(id)))
                    .isInstanceOf(IllegalStateException.class)
                    .hasMessageContaining("已被合同类型引用");
        }
    }

    @Test
    void yardAddPopulatesAuditFieldsAndEndDateIncludesMilliseconds() {
        try (SqlSession session = sqlSessionFactory.openSession(true)) {
            YardServiceImpl service = new YardServiceImpl();
            ReflectionTestUtils.setField(service, "baseMapper", session.getMapper(YardMapper.class));

            YardAddDTO add = new YardAddDTO();
            add.setYardName("洋山堆场");
            add.setYardCode("YS01");
            add.setProvince("310000");
            add.setProvinceName("上海市");
            add.setCity("310100");
            add.setCityName("上海市");
            add.setDistrict("310115");
            add.setDistrictName("浦东新区");
            add.setContact("赵磊");
            add.setContactPhone("13800000000");
            Long yardId = service.addYard(add);

            LocalDate targetDay = LocalDate.of(2026, 11, 25);
            jdbcTemplate.update("UPDATE t_material_yard SET create_time = ? WHERE yard_id = ?",
                    LocalDateTime.of(2026, 11, 25, 23, 59, 59, 500_000_000), yardId);

            YardQuery query = new YardQuery();
            query.setCreateTimeBegin(targetDay);
            query.setCreateTimeEnd(targetDay);
            PageDTO<YardVO> page = service.pageList(query);
            assertThat(page.getTotal()).isEqualTo(1L);
        }
    }
}
