package com.zeroone.star.j9.transport.waybill;

import com.fasterxml.jackson.databind.JsonNode;
import com.fasterxml.jackson.databind.ObjectMapper;
import com.fasterxml.jackson.databind.node.ArrayNode;
import com.fasterxml.jackson.databind.node.ObjectNode;
import com.zeroone.star.j9.transport.TransportApplication;
import com.zeroone.star.j9.transport.waybill.service.WaybillService;
import com.zeroone.star.j9.transport.waybill.service.WaybillRouteService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j9.waybill.FinishTransportDTO;
import com.zeroone.star.project.dto.j9.waybill.ModifyRouteDTO;
import org.junit.jupiter.api.BeforeAll;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.TestInstance;
import org.junit.jupiter.api.condition.EnabledIfEnvironmentVariable;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.boot.test.autoconfigure.web.servlet.AutoConfigureMockMvc;
import org.springframework.boot.test.context.SpringBootTest;
import org.springframework.core.io.ClassPathResource;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.datasource.init.ResourceDatabasePopulator;
import org.springframework.test.context.bean.override.mockito.MockitoBean;
import org.springframework.test.web.servlet.MockMvc;
import org.springframework.test.web.servlet.request.MockHttpServletRequestBuilder;

import javax.sql.DataSource;
import java.math.BigDecimal;
import java.sql.Timestamp;
import java.util.List;
import java.util.concurrent.Callable;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.Executors;
import java.util.concurrent.TimeUnit;

import static org.assertj.core.api.Assertions.assertThat;
import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.post;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.put;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

/** 使用本机Docker MySQL的完整Controller→Service→Mapper集成测试。 */
@SpringBootTest(classes = TransportApplication.class, properties = {
        "spring.config.location=optional:classpath:/waybill-service-test-no-config.yaml",
        "spring.application.name=j9-transport-test",
        "spring.datasource.url=${WAYBILL_TEST_DB_URL:jdbc:mysql://127.0.0.1:13309/tms_waybill_service_test?useUnicode=true&characterEncoding=UTF-8&serverTimezone=Asia/Shanghai}",
        "spring.datasource.username=${WAYBILL_TEST_DB_USER:waybill}",
        "spring.datasource.password=${WAYBILL_TEST_DB_PASSWORD:waybill_local_only}",
        "spring.cloud.nacos.config.enabled=false",
        "spring.cloud.nacos.config.import-check.enabled=false",
        "spring.cloud.nacos.discovery.enabled=false",
        "spring.main.banner-mode=off",
        "spring.jackson.default-property-inclusion=non_null",
        "spring.jackson.serialization.write-dates-as-timestamps=false",
        "springdoc.api-docs.version=OPENAPI_3_0",
        "springdoc.override-with-generic-response=false",
        "springdoc.group-configs[0].group=waybill",
        "springdoc.group-configs[0].paths-to-match=/waybill/**"
})
@AutoConfigureMockMvc
@TestInstance(TestInstance.Lifecycle.PER_CLASS)
@EnabledIfEnvironmentVariable(named = "WAYBILL_MYSQL_TESTS", matches = "true")
class WaybillBusinessIntegrationTest {
    private static final long ID = 8800000000000001L;
    private static final long ENTERPRISE = 88001L;
    private static final long FOREIGN_ENTERPRISE = 88002L;
    private static final String RECEIPT = "https://example.com/receipt.jpg";

    @Autowired private MockMvc mvc;
    @Autowired private ObjectMapper json;
    @Autowired private JdbcTemplate jdbc;
    @Autowired private DataSource dataSource;
    @Autowired private WaybillService service;
    @Autowired private WaybillRouteService routeService;
    @MockitoBean private UserHolder userHolder;

    @BeforeAll
    void prepareDedicatedDatabase() throws Exception {
        try (var connection = dataSource.getConnection()) {
            assertThat(connection.getCatalog()).as("仅允许专用测试数据库")
                    .isEqualTo("tms_waybill_service_test");
        }
        new ResourceDatabasePopulator(new ClassPathResource("waybill/schema.sql")).execute(dataSource);
    }

    @BeforeEach
    void resetFixtures() {
        jdbc.execute("DROP TRIGGER IF EXISTS waybill_test_reject_path");
        jdbc.update("DELETE p FROM t_waybill_path p JOIN t_waybill w ON p.waybill_id = CAST(w.waybill_id AS CHAR) "
                + "WHERE w.enterprise_id IN (?, ?)", ENTERPRISE, FOREIGN_ENTERPRISE);
        jdbc.update("DELETE FROM t_waybill WHERE enterprise_id IN (?, ?)", ENTERPRISE, FOREIGN_ENTERPRISE);
        when(userHolder.getCurrentUser()).thenReturn(UserDTO.builder().id("88001")
                .enterpriseId(ENTERPRISE).userType(1).build());
    }

    @ParameterizedTest
    @CsvSource({"10,true", "20,true", "30,true", "50,false", "99,false"})
    void receiptChecksStatusAndPersists(int state, boolean allowed) throws Exception {
        seed(ID, ENTERPRISE, state);
        JsonNode response = call(post("/waybill/upload-receipt"), receipt(ID, RECEIPT));
        assertThat(response.path("code").asInt()).isEqualTo(allowed ? 10000 : 9999);
        assertThat(read("receipt_attachment", String.class)).isEqualTo(allowed ? RECEIPT : "old.jpg");
        assertThat(read("waybill_status", Integer.class)).isEqualTo(state);
    }

    @ParameterizedTest
    @CsvSource({"10,true", "20,true", "30,false", "50,false", "99,false"})
    void routeChecksStatusAndPreservesRejectedData(int state, boolean allowed) throws Exception {
        seed(ID, ENTERPRISE, state);
        seedPath(ID, 1);
        JsonNode response = call(put("/waybill/modify-route"), route(ID, "新路线", 0));
        assertThat(response.path("code").asInt()).isEqualTo(allowed ? 10000 : 9999);
        assertThat(read("route_name", String.class)).isEqualTo(allowed ? "新路线" : "旧路线");
        assertThat(pathTypes()).isEqualTo(allowed ? List.of(2, 3) : List.of(1));
    }

    @ParameterizedTest
    @CsvSource({"10,false", "20,true", "30,true", "50,false", "99,false"})
    void finishChecksTransitionsAndUsesDatabaseTime(int state, boolean allowed) throws Exception {
        seed(ID, ENTERPRISE, state);
        Timestamp before = state == 30 ? Timestamp.valueOf("2026-01-01 09:00:00") : null;
        if (before != null) jdbc.update("UPDATE t_waybill SET complete_time=? WHERE waybill_id=?", before, ID);
        JsonNode response = call(put("/waybill/finish-transport"), idRequest(ID));
        assertThat(response.path("code").asInt()).isEqualTo(allowed ? 10000 : 9999);
        assertThat(read("waybill_status", Integer.class)).isEqualTo(allowed ? 30 : state);
        Timestamp completed = read("complete_time", Timestamp.class);
        if (allowed) {
            assertThat(completed).isNotNull();
            assertThat(response.path("data").path("completeTime").asText())
                    .isEqualTo(completed.toLocalDateTime().format(java.time.format.DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss")));
            if (before != null) assertThat(completed).isEqualTo(before);
        } else assertThat(completed).isNull();
    }

    @Test
    void repeatedReceiptAndFinishAreIdempotent() throws Exception {
        seed(ID, ENTERPRISE, 20);
        for (int i = 0; i < 2; i++) {
            assertThat(call(post("/waybill/upload-receipt"), receipt(ID, RECEIPT)).path("code").asInt())
                    .isEqualTo(10000);
        }
        JsonNode first = call(put("/waybill/finish-transport"), idRequest(ID));
        jdbc.update("UPDATE t_waybill SET complete_time='2026-01-01 09:00:00' WHERE waybill_id=?", ID);
        JsonNode second = call(put("/waybill/finish-transport"), idRequest(ID));
        assertThat(first.path("code").asInt()).isEqualTo(10000);
        assertThat(second.path("data").path("completeTime").asText()).isEqualTo("2026-01-01 09:00:00");
    }

    @Test
    void completedRecordWithoutCompletionTimeFailsClearly() throws Exception {
        seed(ID, ENTERPRISE, 30);
        JsonNode result = call(put("/waybill/finish-transport"), idRequest(ID));
        assertThat(result.path("code").asInt()).isEqualTo(9999);
        assertThat(result.path("data").asText()).contains("完成时间缺失");
    }

    @Test
    void enterpriseIsolationProtectsAllThreeWrites() throws Exception {
        seed(ID, FOREIGN_ENTERPRISE, 20);
        seedPath(ID, 1);
        assertThat(call(post("/waybill/upload-receipt"), receipt(ID, RECEIPT)).path("code").asInt()).isEqualTo(9999);
        assertThat(call(put("/waybill/modify-route"), route(ID, "新路线", 100)).path("code").asInt()).isEqualTo(9999);
        assertThat(call(put("/waybill/finish-transport"), idRequest(ID)).path("code").asInt()).isEqualTo(9999);
        assertThat(read("receipt_attachment", String.class)).isEqualTo("old.jpg");
        assertThat(read("route_name", String.class)).isEqualTo("旧路线");
        assertThat(read("waybill_status", Integer.class)).isEqualTo(20);
        assertThat(pathTypes()).containsExactly(1);
    }

    @Test
    void missingWaybillIsRejectedForEveryOperation() throws Exception {
        assertThat(call(post("/waybill/upload-receipt"), receipt(ID, RECEIPT)).path("code").asInt()).isEqualTo(9999);
        assertThat(call(put("/waybill/modify-route"), route(ID, "新路线", 100)).path("code").asInt()).isEqualTo(9999);
        assertThat(call(put("/waybill/finish-transport"), idRequest(ID)).path("code").asInt()).isEqualTo(9999);
    }

    @Test
    void anonymousRequestsCannotWrite() throws Exception {
        seed(ID, ENTERPRISE, 20);
        when(userHolder.getCurrentUser()).thenReturn(null);
        assertThat(call(post("/waybill/upload-receipt"), receipt(ID, RECEIPT)).path("code").asInt()).isEqualTo(401);
        assertThat(call(put("/waybill/modify-route"), route(ID, "新路线", 100)).path("code").asInt()).isEqualTo(401);
        assertThat(call(put("/waybill/finish-transport"), idRequest(ID)).path("code").asInt()).isEqualTo(401);
    }

    @Test
    void invalidEnterpriseCannotWrite() throws Exception {
        seed(ID, ENTERPRISE, 20);
        for (Long enterprise : new Long[]{null, 0L, -1L}) {
            when(userHolder.getCurrentUser()).thenReturn(UserDTO.builder().enterpriseId(enterprise).build());
            assertThat(call(put("/waybill/finish-transport"), idRequest(ID)).path("code").asInt()).isEqualTo(401);
        }
    }

    @Test
    void routeRoundTripsOrderingCoordinatesAndOptionalFields() throws Exception {
        seed(ID, ENTERPRISE, 20);
        ObjectNode request = route(ID, "名".repeat(200), Long.MAX_VALUE);
        ArrayNode paths = (ArrayNode) request.path("pathList");
        paths.removeAll();
        for (int type : List.of(4, 1, 3, 2)) {
            paths.add(path(type).put("longitude", new BigDecimal("-180.000000"))
                    .put("latitude", new BigDecimal("90.000000")).put("district", "410102")
                    .put("districtName", "中原区").put("address", "地址" + type)
                    .put("contactName", "联系人").put("contactPhone", "13800138000"));
        }
        JsonNode result = call(put("/waybill/modify-route"), request);
        assertThat(result.path("code").asInt()).isEqualTo(10000);
        assertThat(pathTypes()).containsExactly(4, 1, 3, 2);
        assertThat(read("distance", Long.class)).isEqualTo(Long.MAX_VALUE);
        for (int i = 0; i < 4; i++) {
            JsonNode actual = result.path("data").path("pathList").get(i);
            assertThat(actual.path("address")).isEqualTo(paths.get(i).path("address"));
            assertThat(actual.path("waybillId").asText()).isEqualTo(String.valueOf(ID));
            assertThat(actual.path("waybillPathId").asLong()).isPositive();
            assertThat(actual.path("latitude").decimalValue()).isEqualByComparingTo("90");
            assertThat(actual.path("longitude").decimalValue()).isEqualByComparingTo("-180");
        }
    }

    @Test
    void hundredPathsSucceedAndHundredAndOneAreRejected() throws Exception {
        seed(ID, ENTERPRISE, 10);
        ObjectNode request = route(ID, "批量路线", 0);
        ArrayNode paths = (ArrayNode) request.path("pathList");
        paths.removeAll();
        for (int i = 0; i < 100; i++) paths.add(path(2));
        assertThat(call(put("/waybill/modify-route"), request).path("code").asInt()).isEqualTo(10000);
        paths.add(path(3));
        assertThat(call(put("/waybill/modify-route"), request).path("code").asInt()).isEqualTo(9995);
        assertThat(pathTypes()).hasSize(100);
    }

    @Test
    void receiptLengthBoundaryAndBigintIdentifierArePreserved() throws Exception {
        seed(Long.MAX_VALUE, ENTERPRISE, 20);
        ObjectNode request = receipt(Long.MAX_VALUE, "x".repeat(1000));
        JsonNode result = call(post("/waybill/upload-receipt"), request);
        assertThat(result.path("code").asInt()).isEqualTo(10000);
        assertThat(result.path("data").path("waybillId").asLong()).isEqualTo(Long.MAX_VALUE);
        request.put("receiptAttachment", "x".repeat(1001));
        assertThat(call(post("/waybill/upload-receipt"), request).path("code").asInt()).isEqualTo(9995);
    }

    @ParameterizedTest
    @ValueSource(strings = {"0", "-1", "null", "true", "1.5", "\"1.5\"", "9223372036854775808", "[]", "{}"})
    void invalidIdentifiersAreRejectedWithoutMutation(String invalid) throws Exception {
        seed(ID, ENTERPRISE, 20);
        String request = "{\"waybillId\":" + invalid + "}";
        assertThat(call(put("/waybill/finish-transport"), request).path("code").asInt()).isEqualTo(9995);
        assertThat(read("waybill_status", Integer.class)).isEqualTo(20);
    }

    @Test
    void invalidRouteBoundariesAndNestedFieldsAreRejected() throws Exception {
        seed(ID, ENTERPRISE, 20);
        Object[][] invalid = {{"routeName", " "}, {"routeName", "名".repeat(201)}, {"distance", -1},
                {"distance", 0.5}, {"distance", null}, {"pathList", List.of()}, {"pathList", null}};
        for (Object[] entry : invalid) {
            ObjectNode request = route(ID, "新路线", 100);
            request.set((String) entry[0], json.valueToTree(entry[1]));
            assertThat(call(put("/waybill/modify-route"), request).path("code").asInt()).as("%s", entry[0]).isEqualTo(9995);
        }
        Object[][] invalidPath = {{"type", 0}, {"type", 5}, {"type", 101}, {"type", 2.5},
                {"type", null}, {"province", " "}, {"provinceName", ""}, {"city", null},
                {"cityName", "市".repeat(101)}, {"address", "x".repeat(256)},
                {"longitude", -181}, {"latitude", 91}, {"longitude", 1.0000001}};
        for (Object[] entry : invalidPath) {
            ObjectNode request = route(ID, "新路线", 100);
            ((ObjectNode) request.path("pathList").get(0)).set((String) entry[0], json.valueToTree(entry[1]));
            assertThat(call(put("/waybill/modify-route"), request).path("code").asInt()).as("%s", entry[0]).isEqualTo(9995);
        }
        ObjectNode nullElement = route(ID, "新路线", 100);
        ((ArrayNode) nullElement.path("pathList")).addNull();
        assertThat(call(put("/waybill/modify-route"), nullElement).path("code").asInt()).isEqualTo(9995);
        assertThat(read("route_name", String.class)).isEqualTo("旧路线");
    }

    @Test
    void blankReceiptsAndMalformedJsonAreRejected() throws Exception {
        seed(ID, ENTERPRISE, 20);
        for (String value : new String[]{"", " ", null}) {
            assertThat(call(post("/waybill/upload-receipt"), receipt(ID, value)).path("code").asInt()).isEqualTo(9995);
        }
        assertThat(call(post("/waybill/upload-receipt"), "{").path("code").asInt()).isEqualTo(9995);
        assertThat(read("receipt_attachment", String.class)).isEqualTo("old.jpg");
    }

    @Test
    void failedBatchInsertRollsBackRouteHeaderAndDeletedPaths() throws Exception {
        seed(ID, ENTERPRISE, 20);
        seedPath(ID, 1);
        jdbc.execute("CREATE TRIGGER waybill_test_reject_path BEFORE INSERT ON t_waybill_path FOR EACH ROW "
                + "BEGIN IF NEW.address = '__force_failure__' THEN SIGNAL SQLSTATE '45000' "
                + "SET MESSAGE_TEXT = 'forced test failure'; END IF; END");
        try {
            ObjectNode request = route(ID, "应回滚的新路线", 999);
            ((ObjectNode) request.path("pathList").get(1)).put("address", "__force_failure__");
            JsonNode result = call(put("/waybill/modify-route"), request);
            assertThat(result.path("code").asInt()).isEqualTo(9998);
            assertThat(result.toString()).doesNotContain("SQL", "forced test failure", "jdbc:");
            assertThat(read("route_name", String.class)).isEqualTo("旧路线");
            assertThat(read("distance", Long.class)).isEqualTo(50L);
            assertThat(pathTypes()).containsExactly(1);
        } finally {
            jdbc.execute("DROP TRIGGER IF EXISTS waybill_test_reject_path");
        }
    }

    @Test
    void concurrentCompletionReturnsOneStableCompletionTime() throws Exception {
        seed(ID, ENTERPRISE, 20);
        FinishTransportDTO dto = new FinishTransportDTO();
        dto.setWaybillId(ID);
        List<Object> results = concurrently(() -> service.finishTransport(dto), () -> service.finishTransport(dto));
        JsonNode firstResult = json.valueToTree(results.get(0));
        JsonNode secondResult = json.valueToTree(results.get(1));
        assertThat(firstResult).isEqualTo(secondResult);
        assertThat(read("waybill_status", Integer.class)).isEqualTo(30);
        assertThat(read("complete_time", Timestamp.class)).isNotNull();
    }

    @Test
    void concurrentRouteReplacementsNeverMixPathLists() throws Exception {
        seed(ID, ENTERPRISE, 20);
        ModifyRouteDTO first = json.treeToValue(route(ID, "路线A", 100), ModifyRouteDTO.class);
        ModifyRouteDTO second = json.treeToValue(route(ID, "路线B", 200), ModifyRouteDTO.class);
        second.getPathList().forEach(path -> path.setCityName("洛阳市"));
        concurrently(() -> routeService.modifyRoute(first), () -> routeService.modifyRoute(second));
        String name = read("route_name", String.class);
        assertThat(name).isIn("路线A", "路线B");
        assertThat(read("distance", Long.class)).isEqualTo(name.equals("路线A") ? 100L : 200L);
        assertThat(jdbc.queryForList("SELECT city_name FROM t_waybill_path WHERE waybill_id=?", String.class,
                String.valueOf(ID))).containsExactly(name.equals("路线A") ? "郑州市" : "洛阳市",
                name.equals("路线A") ? "郑州市" : "洛阳市");
    }

    @Test
    void openApiRetainsTypedModelsAndEnumValues() throws Exception {
        JsonNode document = json.readTree(mvc.perform(get("/v3/api-docs/waybill"))
                .andExpect(status().isOk()).andReturn().getResponse().getContentAsString());
        JsonNode schemas = document.path("components").path("schemas");
        assertThat(schemas.path("WaybillPathVO").path("properties").path("type").path("enum").toString())
                .isEqualTo("[1,2,3,4]");
        assertThat(schemas.path("ModifyRouteVO").path("properties").path("pathList").path("items").path("$ref").asText())
                .endsWith("/WaybillPathVO");
    }

    private List<Object> concurrently(Callable<?> first, Callable<?> second) throws Exception {
        var executor = Executors.newFixedThreadPool(2);
        var start = new CountDownLatch(1);
        try {
            var a = executor.submit(() -> { start.await(); return first.call(); });
            var b = executor.submit(() -> { start.await(); return second.call(); });
            start.countDown();
            return List.of(a.get(15, TimeUnit.SECONDS), b.get(15, TimeUnit.SECONDS));
        } finally {
            executor.shutdownNow();
        }
    }

    @Test
    void controllerValidationFollowsGroupConventionWithoutHv000151() throws Exception {
        assertThat(com.zeroone.star.project.j9.waybill.WaybillApis.class.isAssignableFrom(WaybillController.class)).isTrue();
        assertThat(com.zeroone.star.project.j9.waybill.WaybillRouteApis.class.isAssignableFrom(WaybillRouteController.class)).isTrue();
        for (Class<?> api : List.of(com.zeroone.star.project.j9.waybill.WaybillApis.class,
                com.zeroone.star.project.j9.waybill.WaybillRouteApis.class)) {
            for (var method : api.getDeclaredMethods()) {
                for (var parameter : method.getParameters()) {
                    assertThat(parameter.getAnnotations()).noneMatch(annotation ->
                            annotation.annotationType().getPackageName().startsWith("jakarta.validation"));
                }
            }
        }
        for (Class<?> controller : List.of(WaybillController.class, WaybillRouteController.class)) {
            assertThat(controller.isAnnotationPresent(org.springframework.validation.annotation.Validated.class)).isFalse();
        }
        // 构造合法请求实际进入保留implements的Controller，而非只检查注解文本。
        seed(ID, ENTERPRISE, 20);
        assertThat(call(post("/waybill/upload-receipt"), receipt(ID, RECEIPT)).path("code").asInt()).isEqualTo(10000);
        assertThat(call(put("/waybill/modify-route"), route(ID, "规范校验路线", 100)).path("code").asInt()).isEqualTo(10000);
        assertThat(call(put("/waybill/finish-transport"), idRequest(ID)).path("code").asInt()).isEqualTo(10000);
    }

    @Test
    void savedRouteCanBeReadBackInSubmissionOrder() throws Exception {
        seed(ID, ENTERPRISE, 20);
        ObjectNode request = route(ID, "路线回显", 120);
        JsonNode written = call(put("/waybill/modify-route"), request);
        JsonNode read = json.readTree(mvc.perform(get("/waybill/path/info").param("waybillId", String.valueOf(ID)))
                .andExpect(status().isOk()).andReturn().getResponse().getContentAsString(java.nio.charset.StandardCharsets.UTF_8));
        assertThat(read.path("code").asInt()).isEqualTo(10000);
        assertThat(read.path("data").path("pathList")).isEqualTo(written.path("data").path("pathList"));
        assertThat(read.path("data").path("distance").asLong()).isEqualTo(120L);
        // 专用库完全沿用最新j9原始DDL，不依赖之前提出的sort_order迁移。
        assertThat(jdbc.queryForObject("SELECT COUNT(*) FROM information_schema.COLUMNS "
                + "WHERE TABLE_SCHEMA=DATABASE() AND TABLE_NAME='t_waybill_path' AND COLUMN_NAME='sort_order'", Integer.class)).isZero();
    }

    @Test
    void routeQueryValidatesParametersAndEnterprise() throws Exception {
        seed(ID, FOREIGN_ENTERPRISE, 20);
        for (String value : List.of("0", "-1", "abc")) {
            String body = mvc.perform(get("/waybill/path/info").param("waybillId", value))
                    .andExpect(status().isOk()).andReturn().getResponse().getContentAsString(java.nio.charset.StandardCharsets.UTF_8);
            assertThat(json.readTree(body).path("code").asInt()).isEqualTo(9995);
        }
        String body = mvc.perform(get("/waybill/path/info").param("waybillId", String.valueOf(ID)))
                .andExpect(status().isOk()).andReturn().getResponse().getContentAsString(java.nio.charset.StandardCharsets.UTF_8);
        assertThat(json.readTree(body).path("code").asInt()).isEqualTo(9999);
    }

    private void seed(long id, long enterpriseId, int state) {
        jdbc.update("INSERT INTO t_waybill (waybill_id, waybill_number, order_id, shipper_id, enterprise_id, "
                        + "waybill_status, settle_type, driver_id, vehicle_id, load_time, create_user_id, create_user_name, "
                        + "route_name, distance, receipt_attachment) VALUES (?, ?, 1, 1, ?, ?, 10, 1, 1, NOW(), 1, '测试', '旧路线', 50, 'old.jpg')",
                id, "TEST-" + id, enterpriseId, state);
    }

    private void seedPath(long id, int type) {
        jdbc.update("INSERT INTO t_waybill_path (waybill_path_id, waybill_id, type, province, province_name, city, city_name) "
                + "VALUES (?, ?, ?, '410000', '河南省', '410100', '郑州市')", id, String.valueOf(id), type);
    }

    private <T> T read(String column, Class<T> type) {
        return jdbc.queryForObject("SELECT " + column + " FROM t_waybill WHERE waybill_id=?", type, ID);
    }

    private List<Integer> pathTypes() {
        return jdbc.queryForList("SELECT type FROM t_waybill_path WHERE waybill_id=? ORDER BY waybill_path_id",
                Integer.class, String.valueOf(ID));
    }

    private ObjectNode idRequest(long id) { return json.createObjectNode().put("waybillId", id); }

    private ObjectNode receipt(long id, String value) {
        return idRequest(id).put("receiptAttachment", value);
    }

    private ObjectNode route(long id, String name, long distance) {
        ObjectNode dto = idRequest(id).put("routeName", name).put("distance", distance);
        dto.putArray("pathList").add(path(2)).add(path(3));
        return dto;
    }

    private ObjectNode path(int type) {
        return json.createObjectNode().put("type", type).put("province", "410000")
                .put("provinceName", "河南省").put("city", "410100").put("cityName", "郑州市");
    }

    private JsonNode call(MockHttpServletRequestBuilder request, Object body) throws Exception {
        String content = body instanceof String text ? text : json.writeValueAsString(body);
        return json.readTree(mvc.perform(request.contentType("application/json").content(content))
                .andExpect(status().isOk()).andReturn().getResponse().getContentAsString(java.nio.charset.StandardCharsets.UTF_8));
    }
}
