package com.zeroone.star.j9.transport.order;

import com.fasterxml.jackson.databind.ObjectMapper;
import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.j9.transport.order.service.OrderService;
import com.zeroone.star.j9.transport.order.service.impl.OrderServiceImpl;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.config.mybatis.MybatisPlusConfig;
import com.zeroone.star.project.dto.j9.order.OrderAddDTO;
import com.zeroone.star.project.dto.j9.order.OrderGoodsDTO;
import com.zeroone.star.project.dto.j9.order.OrderPathDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.EhResultWrapper;
import com.zeroone.star.project.exception.GlobalExceptionHandler;
import com.zeroone.star.project.query.j9.order.OrderPageQuery;
import com.zeroone.star.project.vo.JsonVO;
import java.math.BigDecimal;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;
import org.apache.ibatis.annotations.Mapper;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.condition.EnabledIfEnvironmentVariable;
import org.mybatis.spring.annotation.MapperScan;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.boot.SpringBootConfiguration;
import org.springframework.boot.autoconfigure.EnableAutoConfiguration;
import org.springframework.boot.test.autoconfigure.web.servlet.AutoConfigureMockMvc;
import org.springframework.boot.test.context.SpringBootTest;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Import;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.test.context.DynamicPropertyRegistry;
import org.springframework.test.context.DynamicPropertySource;
import org.springframework.test.web.servlet.MockMvc;

import static org.assertj.core.api.Assertions.assertThat;
import static org.assertj.core.api.Assertions.assertThatThrownBy;
import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.post;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

/**
 * 使用独立MySQL测试库验证真实SQL、事务、企业隔离及三个HTTP入口。
 * 测试库必须由调用方单独创建，禁止指向业务库。
 *
 * @author Aixchen
 */
@EnabledIfEnvironmentVariable(named = "ORDER_TEST_DB_URL", matches = ".+/zo_tms_order_test_[^?]+.*")
@SpringBootTest(classes = OrderBusinessIntegrationTest.TestApplication.class, properties = {
        "spring.config.name=order-business-test",
        "spring.cloud.nacos.config.enabled=false",
        "spring.cloud.nacos.config.import-check.enabled=false",
        "spring.cloud.nacos.discovery.enabled=false",
        "spring.cloud.discovery.enabled=false",
        "spring.main.banner-mode=off",
        "spring.autoconfigure.exclude=com.alibaba.druid.spring.boot3.autoconfigure.DruidDataSourceAutoConfigure",
        "spring.datasource.type=com.zaxxer.hikari.HikariDataSource",
        "mybatis-plus.configuration.map-underscore-to-camel-case=true"
})
@AutoConfigureMockMvc
class OrderBusinessIntegrationTest {
    private static final UserDTO USER = UserDTO.builder().id("201").username("订单测试员工")
            .enterpriseId(101L).userType(1).isEnabled((byte) 1).build();
    private static final UserDTO OTHER = UserDTO.builder().id("202").username("其他企业员工")
            .enterpriseId(102L).userType(1).isEnabled((byte) 1).build();

    @Autowired private OrderService service;
    @Autowired private JdbcTemplate jdbc;
    @Autowired private MockMvc mvc;
    @Autowired private ObjectMapper json;
    @org.springframework.test.context.bean.override.mockito.MockitoBean
    private UserHolder holder;

    @DynamicPropertySource
    static void database(DynamicPropertyRegistry registry) {
        registry.add("spring.datasource.url", () -> System.getenv("ORDER_TEST_DB_URL"));
        registry.add("spring.datasource.username", () -> System.getenv("ORDER_TEST_DB_USERNAME"));
        registry.add("spring.datasource.password", () -> System.getenv("ORDER_TEST_DB_PASSWORD"));
    }

    @SpringBootConfiguration
    @EnableAutoConfiguration
    @MapperScan(basePackages = "com.zeroone.star.j9.transport.order", annotationClass = Mapper.class)
    @Import({OrderServiceImpl.class, OrderController.class, MybatisPlusConfig.class, GlobalExceptionHandler.class})
    static class TestApplication {
        @Bean EhResultWrapper wrapper() { return JsonVO::create; }
    }

    @BeforeEach
    void fixtures() {
        // 本类只在专属空库中运行；基础数据固定，业务数据在每项测试后清理。
        for (long enterprise : List.of(101L, 102L)) {
            jdbc.update("INSERT IGNORE INTO t_oa_enterprise (enterprise_id,enterprise_name,unified_social_credit_code,contact,contact_phone,create_user_id,create_user_name) VALUES (?,?,?,?,?,?,?)",
                    enterprise, "测试企业" + enterprise, "TEST" + enterprise, "测试联系人", "13800000000", 201L, "测试员工");
        }
        for (long employee : List.of(201L, 202L)) {
            jdbc.update("INSERT IGNORE INTO t_employee (employee_id,login_name,login_pwd,actual_name,department_id,enterprise_id) VALUES (?,?,?,?,?,?)",
                    employee, "test" + employee, "test-only", "测试员工" + employee, 1L, employee == 201 ? 101L : 102L);
        }
        jdbc.update("INSERT IGNORE INTO t_shipper (shipper_id,enterprise_id,consignor,short_name,manager_id,audit_status,create_user_id,create_user_name) VALUES (301,101,'测试货主','货主简称',201,1,201,'测试员工')");
        jdbc.update("INSERT IGNORE INTO t_dict_key (dict_key_id,key_code,key_name) VALUES (103,'cargoTypeClassificationCode','货物类型')");
        jdbc.update("INSERT IGNORE INTO t_dict_value (dict_value_id,dict_key_id,value_code,value_name) VALUES (1003,103,'0100','木材')");
        jdbc.update("INSERT IGNORE INTO t_material_business_type (business_type_id,business_type_name,business_type_code,enterprise_id,trip_type,default_flag,create_user_id,create_user_name) VALUES (401,'订舱','BOOK',101,1,0,201,'测试员工')");
        jdbc.update("INSERT IGNORE INTO t_material_cabinet (cabinet_id,cabinet_name,enterprise_id,tare,default_flag,create_user_id) VALUES (402,'40HQ',101,4.00,0,201)");
        jdbc.update("INSERT IGNORE INTO t_transport_route (transport_route_id,transport_route_name,transport_route_type,enterprise_id,create_user_id,create_user_name) VALUES (403,'郑州至西安',1,101,201,'测试员工')");
        jdbc.update("INSERT IGNORE INTO t_oa_enterprise (enterprise_id,enterprise_name,type,unified_social_credit_code,contact,contact_phone,create_user_id,create_user_name) VALUES (103,'网络货运平台',2,'TEST103','测试联系人','13800000000',201,'测试员工')");
        when(holder.getCurrentUser()).thenReturn(USER);
    }

    @AfterEach
    void cleanup() {
        for (String table : List.of("t_waybill_split_transport", "t_waybill_goods", "t_waybill", "t_order_path", "t_order_goods", "t_order")) {
            jdbc.update("DELETE FROM " + table);
        }
    }

    /** 三个入口实际调用Service和Mapper，并保存、回显9.50税点及三位小数货物量。 */
    @Test
    void shouldCreateReadAndListThroughHttp() throws Exception {
        String response = mvc.perform(post("/order/add-order").contentType("application/json")
                        .content(json.writeValueAsString(request())))
                .andExpect(status().isOk()).andExpect(jsonPath("$.code").value(10000))
                .andReturn().getResponse().getContentAsString(java.nio.charset.StandardCharsets.UTF_8);
        long id = json.readTree(response).path("data").asLong();
        assertThat(id).isPositive();
        assertThat(count("t_order")).isEqualTo(1);
        assertThat(count("t_order_goods")).isEqualTo(2);
        assertThat(count("t_order_path")).isEqualTo(2);
        assertThat(jdbc.queryForObject("SELECT order_id FROM t_order_goods LIMIT 1", String.class)).isEqualTo(Long.toString(id));
        mvc.perform(get("/order/query-order-detail/" + id)).andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.data.taxPoint").value(9.50))
                .andExpect(jsonPath("$.data.goodsList.length()").value(2))
                .andExpect(jsonPath("$.data.goodsList[0].goodsTypeName").value("木材"))
                .andExpect(jsonPath("$.data.pathList[0].type").value(2));
        mvc.perform(post("/order/query-order-page").contentType("application/json").content("{}"))
                .andExpect(jsonPath("$.code").value(10000)).andExpect(jsonPath("$.data.total").value(1))
                .andExpect(jsonPath("$.data.rows.length()").value(1));
        assertThat(service.getOrderDetail(id, USER).getGoodsList().get(0).getGoodsQuantity())
                .isEqualByComparingTo("20.125");
    }

    /** 模拟子表数据库写入失败，确认主表和已插入子表均回滚。 */
    @Test
    void shouldRollbackAllTablesOnChildWriteFailure() {
        OrderAddDTO dto = request();
        dto.getGoodsList().get(1).setGoodsName("X".repeat(101));
        assertThatThrownBy(() -> service.saveOrder(dto, USER)).isInstanceOf(org.springframework.dao.DataAccessException.class);
        assertThat(count("t_order")).isZero();
        assertThat(count("t_order_goods")).isZero();
        assertThat(count("t_order_path")).isZero();
    }

    /** 企业范围在SQL层生效，未登录、已删除与不存在订单均不能泄漏数据。 */
    @Test
    void shouldEnforceEnterpriseAndAuthentication() throws Exception {
        Long id = service.saveOrder(request(), USER);
        assertThat(service.listOrderPage(new OrderPageQuery(), OTHER).getRows()).isEmpty();
        assertThatThrownBy(() -> service.getOrderDetail(id, OTHER)).isInstanceOf(BusinessException.class);
        when(holder.getCurrentUser()).thenReturn(null);
        mvc.perform(get("/order/query-order-detail/" + id)).andExpect(jsonPath("$.code").value(401));
        when(holder.getCurrentUser()).thenReturn(USER);
        jdbc.update("UPDATE t_order SET deleted_flag=1 WHERE order_id=?", id);
        mvc.perform(get("/order/query-order-detail/" + id)).andExpect(jsonPath("$.code").value(ResultStatus.FAIL.getCode()));
        mvc.perform(get("/order/query-order-detail/0")).andExpect(jsonPath("$.code").value(9995));
        mvc.perform(get("/order/query-order-detail/999999")).andExpect(jsonPath("$.code").value(9999));
    }

    /** 多条货物匹配也只分页一条订单，结束日期包含当天，显式取消状态优先。 */
    @Test
    void shouldFilterAndPageWithoutDuplicateOrders() {
        Long first = service.saveOrder(request(), USER);
        Long second = service.saveOrder(request(), USER);
        jdbc.update("UPDATE t_order SET create_time='2026-11-29 23:59:59' WHERE order_id=?", first);
        jdbc.update("UPDATE t_order SET create_time='2026-11-30 00:00:00',status=70 WHERE order_id=?", second);
        OrderPageQuery q = new OrderPageQuery();
        q.setKeywords("木材");
        q.setCargoTypeClassificationCode("0100");
        q.setStartTime(LocalDate.of(2026, 11, 29));
        q.setEndTime(LocalDate.of(2026, 11, 29));
        q.setPageSize(1);
        q.setManagerIdList(List.of(201L));
        var page = service.listOrderPage(q, USER);
        assertThat(page.getTotal()).isEqualTo(1);
        assertThat(page.getRows()).extracting("orderId").containsExactly(first);
        q.setPageIndex(2);
        assertThat(service.listOrderPage(q, USER).getRows()).isEmpty();
        q = new OrderPageQuery();
        q.setStatus(70);
        assertThat(service.listOrderPage(q, USER).getRows()).extracting("orderId").containsExactly(second);
        q = new OrderPageQuery();
        q.setHideCancelFlag(false);
        assertThat(service.listOrderPage(q, USER).getTotal()).isEqualTo(2);
    }

    /** 参考系统口径：有效运单占用货物，作废运单和分段地点不会重复扣减。 */
    @Test
    void shouldComputeRemainingGoodsWithoutCountingSplitLocations() {
        Long order = service.saveOrder(request(), USER);
        Long goods = jdbc.queryForObject("SELECT MIN(order_goods_id) FROM t_order_goods", Long.class);
        for (int i = 0; i < 2; i++) {
            long waybill = 501L + i;
            jdbc.update("INSERT INTO t_waybill (waybill_id,waybill_number,split_transport_flag,order_id,shipper_id,enterprise_id,waybill_status,settle_type,driver_id,vehicle_id,load_time,create_user_id,create_user_name) VALUES (?,?,1,?,301,101,?,10,1,1,NOW(),201,'测试员工')",
                    waybill, "TEST" + waybill, order, i == 0 ? 20 : 50);
            jdbc.update("INSERT INTO t_waybill_goods (waybill_goods_id,waybill_id,order_id,order_goods_id,goods_type,goods_name,goods_quantity,goods_unit) VALUES (?,?,?,?, '0100','木材',?,40)",
                    601L + i, waybill, order, goods, i == 0 ? new BigDecimal("5.125") : new BigDecimal("8"));
        }
        jdbc.update("INSERT INTO t_waybill_split_transport (split_transport_id,waybill_id,driver_id,province,province_name,city,city_name) VALUES (701,501,1,'410000','河南省','410100','郑州市'),(702,501,2,'420000','湖北省','420100','武汉市')");
        assertThat(service.getOrderDetail(order, USER).getGoodsList().get(0).getRemainGoodsQuantity())
                .isEqualByComparingTo("15.000");
    }

    /** 基础数据越权或缺少装卸货地点，在写入前返回明确业务失败。 */
    @Test
    void shouldRejectInvalidReferencesAndPaths() {
        OrderAddDTO dto = request();
        dto.setScheduleId(202L);
        assertThatThrownBy(() -> service.saveOrder(dto, USER)).isInstanceOf(BusinessException.class);
        dto.setScheduleId(201L);
        dto.setPathList(List.of(path(2, "郑州市")));
        assertThatThrownBy(() -> service.saveOrder(dto, USER)).hasMessage("缺少卸货地点");
        assertThat(count("t_order")).isZero();
    }

    /** 集装箱和网络货运可保存、回显，组合筛选及装卸货日期均生效。 */
    @Test
    void shouldPersistContainerNetworkOrderAndApplyAllFilters() {
        OrderAddDTO dto = request();
        dto.setBusinessTypeCode(1002998);
        dto.setContainerBusinessTypeId(401L);
        dto.setCabinetId(402L);
        dto.setTransportRouteId(403L);
        dto.setOrderType(2);
        dto.setNftEnterpriseId(103L);
        dto.setSplitTransportFlag(true);
        dto.setAreaId("AREA_TEST");
        dto.setShipperContact("测试联系人");
        dto.setLatestPackingTime(LocalDateTime.of(2026, 11, 28, 8, 0));
        Long id = service.saveOrder(dto, USER);
        var detail = service.getOrderDetail(id, USER);
        assertThat(detail.getCabinetName()).isEqualTo("40HQ");
        assertThat(detail.getContainerBusinessTypeName()).isEqualTo("订舱");
        assertThat(detail.getTransportRouteName()).isEqualTo("郑州至西安");
        assertThat(detail.getEnterpriseName()).isEqualTo("测试企业101");
        OrderPageQuery q = new OrderPageQuery();
        q.setOrderNo(detail.getOrderNo());
        q.setShipperId(301L);
        q.setScheduleId(201L);
        q.setManagerIdList(List.of(201L));
        q.setConsignor("测试货主");
        q.setShortName("货主简称");
        q.setShipperContact("测试联系人");
        q.setCreateUserName(USER.getUsername());
        q.setPlacingLocation("郑州");
        q.setUnloadingLocation("西安");
        q.setBusinessTypeCode(1002998);
        q.setOrderType(2);
        q.setAreaId("AREA_TEST");
        q.setContainerBusinessTypeId(401L);
        q.setCabinetId(402L);
        q.setSplitTransportFlag(true);
        q.setScheduleFlag(false);
        q.setStatus(50);
        q.setLatestPackingTimeStart(LocalDate.of(2026, 11, 28));
        q.setLatestPackingTimeEnd(LocalDate.of(2026, 11, 28));
        q.setStartLoadTime(LocalDate.of(2026, 11, 29));
        q.setEndLoadTime(LocalDate.of(2026, 11, 29));
        q.setStartUnloadTime(LocalDate.of(2026, 11, 30));
        q.setEndUnloadTime(LocalDate.of(2026, 11, 30));
        assertThat(service.listOrderPage(q, USER).getRows()).extracting("orderId").containsExactly(id);
        q.setEndUnloadTime(LocalDate.of(2026, 11, 29));
        assertThat(service.listOrderPage(q, USER).getRows()).isEmpty();
    }

    private int count(String table) {
        return jdbc.queryForObject("SELECT COUNT(1) FROM " + table, Integer.class);
    }

    /** 地址字段允许255字符；主表100字符摘要不应导致保存失败或丢失明细。 */
    @Test
    void shouldKeepFullLongAddressAndFilterByItsSuffix() {
        OrderAddDTO dto = request();
        String address = "详细地址".repeat(30) + "末端仓库";
        dto.getPathList().get(0).setAddress(address);
        Long id = service.saveOrder(dto, USER);
        var detail = service.getOrderDetail(id, USER);
        assertThat(detail.getPathList().get(0).getAddress()).isEqualTo(address);
        assertThat(detail.getPlacingLocation()).endsWith("…").hasSize(100);
        OrderPageQuery q = new OrderPageQuery();
        q.setPlacingLocation("末端仓库");
        assertThat(service.listOrderPage(q, USER).getRows()).extracting("orderId").containsExactly(id);
    }

    /** 极端页码不能因Long溢出回到第一页。 */
    @Test
    void shouldRejectOverflowingPageOffset() throws Exception {
        service.saveOrder(request(), USER);
        mvc.perform(post("/order/query-order-page").contentType("application/json")
                        .content("{\"pageIndex\":9223372036854775807,\"pageSize\":10}"))
                .andExpect(jsonPath("$.code").value(9995));
    }

    /** 字段上下界与空集合通过真实HTTP校验拦截，不产生任何业务记录。 */
    @Test
    void shouldRejectFieldBoundariesBeforeWriting() throws Exception {
        for (String fragment : List.of("\"taxPoint\":-0.01", "\"taxPoint\":100.01", "\"taxPoint\":9.501",
                "\"singleTripReceiveAmount\":-0.0001", "\"singleTripFreightAmount\":1.00001",
                "\"remark\":\"" + "X".repeat(201) + "\"", "\"goodsList\":[]", "\"pathList\":[]",
                "\"goodsList\":[null]", "\"pathList\":[null]", "\"businessTypeCode\":999")) {
            var body = (com.fasterxml.jackson.databind.node.ObjectNode) json.valueToTree(request());
            body.setAll((com.fasterxml.jackson.databind.node.ObjectNode) json.readTree("{" + fragment + "}"));
            mvc.perform(post("/order/add-order").contentType("application/json").content(body.toString()))
                    .andExpect(jsonPath("$.code").value(9995));
        }
        assertThat(count("t_order")).isZero();
    }

    /** 身份字段缺失、非员工、停用用户及越界数字ID均不能读写。 */
    @Test
    void shouldRejectInvalidIdentities() throws Exception {
        for (UserDTO user : List.of(
                UserDTO.builder().id("201").userType(1).build(),
                UserDTO.builder().id("201").enterpriseId(101L).userType(2).build(),
                UserDTO.builder().id("201").enterpriseId(101L).userType(1).isEnabled((byte) 0).build(),
                UserDTO.builder().id("9223372036854775808").enterpriseId(101L).userType(1).build())) {
            when(holder.getCurrentUser()).thenReturn(user);
            mvc.perform(post("/order/add-order").contentType("application/json").content(json.writeValueAsString(request())))
                    .andExpect(jsonPath("$.code").value(401));
            mvc.perform(post("/order/query-order-page").contentType("application/json").content("{}"))
                    .andExpect(jsonPath("$.code").value(401));
        }
        assertThat(count("t_order")).isZero();
    }

    /** 最后写入的地点失败时，订单和已经保存的全部货物也必须回滚。 */
    @Test
    void shouldRollbackWhenPathStorageFails() {
        OrderAddDTO dto = request();
        dto.getPathList().get(1).setAddress("X".repeat(256));
        assertThatThrownBy(() -> service.saveOrder(dto, USER)).isInstanceOf(org.springframework.dao.DataAccessException.class);
        assertThat(count("t_order")).isZero();
        assertThat(count("t_order_goods")).isZero();
        assertThat(count("t_order_path")).isZero();
    }

    /** 关联授权允许跨所属企业使用基础数据，但停用或删除后不能使用。 */
    @Test
    void shouldRespectReferenceSharingAndDisabledFlags() {
        try {
            jdbc.update("UPDATE t_shipper SET enterprise_id=102,manager_id=NULL WHERE shipper_id=301");
            assertThatThrownBy(() -> service.saveOrder(request(), USER)).isInstanceOf(BusinessException.class);
            jdbc.update("INSERT INTO t_shipper_enterprise (id,shipper_id,enterprise_id) VALUES (801,301,101)");
            jdbc.update("UPDATE t_employee SET enterprise_id=102 WHERE employee_id=201");
            jdbc.update("INSERT INTO t_oa_enterprise_employee (enterprise_employee_id,enterprise_id,employee_id) VALUES (802,'101','201')");
            Long id = service.saveOrder(request(), USER);
            assertThat(service.getOrderDetail(id, USER).getManagerId()).isNull();
            jdbc.update("UPDATE t_shipper SET disable_flag=1 WHERE shipper_id=301");
            assertThatThrownBy(() -> service.saveOrder(request(), USER)).isInstanceOf(BusinessException.class);
            jdbc.update("UPDATE t_shipper SET disable_flag=0 WHERE shipper_id=301");
            jdbc.update("UPDATE t_employee SET leave_flag=1 WHERE employee_id=201");
            assertThatThrownBy(() -> service.saveOrder(request(), USER)).isInstanceOf(BusinessException.class);
        } finally {
            jdbc.update("UPDATE t_shipper SET enterprise_id=101,manager_id=201,disable_flag=0 WHERE shipper_id=301");
            jdbc.update("UPDATE t_employee SET enterprise_id=101,leave_flag=0 WHERE employee_id=201");
            jdbc.update("DELETE FROM t_shipper_enterprise WHERE id=801");
            jdbc.update("DELETE FROM t_oa_enterprise_employee WHERE enterprise_employee_id=802");
        }
    }

    /** 单实例并发创建不串单、不丢子表；此测试不把重复提交视作同一业务请求。 */
    @Test
    void shouldCreateConcurrentOrdersWithoutIdCollisions() {
        var pool = java.util.concurrent.Executors.newFixedThreadPool(4);
        try {
            var futures = java.util.stream.IntStream.range(0, 8)
                    .mapToObj(i -> java.util.concurrent.CompletableFuture.supplyAsync(
                            () -> service.saveOrder(request(), USER), pool)).toList();
            var ids = futures.stream().map(java.util.concurrent.CompletableFuture::join).toList();
            assertThat(ids).doesNotHaveDuplicates().hasSize(8);
            assertThat(count("t_order")).isEqualTo(8);
            assertThat(count("t_order_goods")).isEqualTo(16);
            assertThat(count("t_order_path")).isEqualTo(16);
            assertThat(jdbc.queryForObject("SELECT COUNT(DISTINCT order_no) FROM t_order", Integer.class)).isEqualTo(8);
        } finally {
            pool.shutdown();
        }
    }

    /** 非空但不存在或已删除的字典编码，不能绕过字段校验保存订单。 */
    @Test
    void shouldRejectUnknownOrDeletedGoodsTypes() throws Exception {
        OrderAddDTO dto = request();
        dto.getGoodsList().get(0).setGoodsType("NOT_A_GOODS_TYPE");
        mvc.perform(post("/order/add-order").contentType("application/json").content(json.writeValueAsString(dto)))
                .andExpect(jsonPath("$.code").value(9999));
        try {
            jdbc.update("UPDATE t_dict_value SET deleted_flag=1 WHERE dict_value_id=1003");
            assertThatThrownBy(() -> service.saveOrder(request(), USER))
                    .isInstanceOf(BusinessException.class).hasMessage("货物类型不存在或已停用");
            assertThat(count("t_order")).isZero();
            assertThat(count("t_order_goods")).isZero();
            assertThat(count("t_order_path")).isZero();
        } finally {
            jdbc.update("UPDATE t_dict_value SET deleted_flag=0 WHERE dict_value_id=1003");
        }
    }

    private OrderAddDTO request() {
        OrderAddDTO dto = new OrderAddDTO();
        dto.setShipperId(301L);
        dto.setScheduleId(201L);
        dto.setBusinessTypeCode(1002996);
        dto.setTaxPoint(new BigDecimal("9.50"));
        dto.setLoadTime(LocalDateTime.of(2026, 11, 29, 9, 0));
        dto.setUnloadTime(LocalDateTime.of(2026, 11, 30, 9, 0));
        dto.setSingleTripReceiveAmount(new BigDecimal("3600.1234"));
        dto.setSingleTripFreightAmount(new BigDecimal("2800.5678"));
        dto.setGoodsList(List.of(goods("木材一", "20.125"), goods("木材二", "10.000")));
        dto.setPathList(List.of(path(2, "郑州市"), path(3, "西安市")));
        return dto;
    }

    private OrderGoodsDTO goods(String name, String quantity) {
        OrderGoodsDTO dto = new OrderGoodsDTO();
        dto.setGoodsType("0100");
        dto.setGoodsName(name);
        dto.setGoodsQuantity(new BigDecimal(quantity));
        dto.setGoodsUnit(40);
        return dto;
    }

    private OrderPathDTO path(int type, String city) {
        OrderPathDTO dto = new OrderPathDTO();
        dto.setType(type);
        dto.setProvince("410000");
        dto.setProvinceName("河南省");
        dto.setCity("410100");
        dto.setCityName(city);
        return dto;
    }
}
