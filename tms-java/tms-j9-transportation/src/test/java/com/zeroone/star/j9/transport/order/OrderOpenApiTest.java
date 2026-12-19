package com.zeroone.star.j9.transport.order;

import com.baomidou.mybatisplus.autoconfigure.MybatisPlusAutoConfiguration;
import com.fasterxml.jackson.databind.JsonNode;
import com.fasterxml.jackson.databind.ObjectMapper;
import com.zeroone.star.j9.transport.order.service.OrderService;
import com.zeroone.star.project.components.jwt.JwtComponent;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.config.swagger.SwaggerConfig;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.exception.GlobalExceptionHandler;
import com.zeroone.star.project.exception.EhResultWrapper;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.j9.order.OrderApis;
import com.zeroone.star.project.enums.ResultStatus;
import org.springframework.context.annotation.Bean;
import com.zeroone.star.project.dto.j9.order.OrderAddDTO;
import com.zeroone.star.project.dto.j9.order.OrderGoodsDTO;
import com.zeroone.star.project.query.j9.order.OrderPageQuery;
import com.zeroone.star.project.vo.j9.order.OrderDetailVO;
import com.zeroone.star.project.vo.j9.order.OrderGoodsVO;
import com.zeroone.star.project.vo.j9.order.OrderListVO;
import jakarta.validation.Validator;
import java.math.BigDecimal;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;
import org.junit.jupiter.api.Test;
import org.mockito.Mockito;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.boot.SpringBootConfiguration;
import org.springframework.boot.autoconfigure.EnableAutoConfiguration;
import org.springframework.boot.autoconfigure.jdbc.DataSourceAutoConfiguration;
import org.springframework.boot.test.autoconfigure.web.servlet.AutoConfigureMockMvc;
import org.springframework.boot.test.context.SpringBootTest;
import org.springframework.context.annotation.Import;
import org.springframework.test.web.servlet.MockMvc;

import static org.assertj.core.api.Assertions.assertThat;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.post;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.put;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.multipart;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;

/**
 * 验证订单接口契约并从实际文档端点导出OpenAPI，不依赖业务数据库。
 *
 * @author j9
 */
@SpringBootTest(classes = OrderOpenApiTest.DocumentApplication.class, properties = {
        "spring.config.name=order-document-test",
        "spring.autoconfigure.exclude=org.springframework.boot.autoconfigure.jdbc.DataSourceAutoConfiguration,"
                + "com.baomidou.mybatisplus.autoconfigure.MybatisPlusAutoConfiguration",
        "spring.cloud.nacos.config.enabled=false",
        "spring.cloud.nacos.config.import-check.enabled=false",
        "spring.cloud.nacos.discovery.enabled=false",
        "spring.cloud.discovery.enabled=false",
        "spring.main.banner-mode=off",
        "springdoc.api-docs.version=OPENAPI_3_0",
        "springdoc.paths-to-match=/order/**"
})
@AutoConfigureMockMvc
class OrderOpenApiTest {

    @Autowired
    private MockMvc mockMvc;

    @Autowired
    private ObjectMapper objectMapper;

    @Autowired
    private Validator validator;

    /** 文档验证专用启动配置，仅装配订单Controller与现有文档配置。 */
    @SpringBootConfiguration
    @EnableAutoConfiguration(exclude = {DataSourceAutoConfiguration.class,
            MybatisPlusAutoConfiguration.class})
    @Import({OrderController.class, SwaggerConfig.class, GlobalExceptionHandler.class})
    static class DocumentApplication {
        /** 使用与实际运输模块相同的响应包装器。 */
        @Bean
        EhResultWrapper exceptionResultWrapper() {
            return JsonVO::create;
        }

        /** 文档测试不连接数据库，用 Mock 顶替业务层。 */
        @Bean
        OrderService orderService() {
            return Mockito.mock(OrderService.class);
        }

        /** 提供固定企业身份，避免 Controller 因取不到登录信息提前拒绝。 */
        @Bean
        UserHolder userHolder() {
            UserHolder holder = Mockito.mock(UserHolder.class);
            Mockito.when(holder.getCurrentUser()).thenReturn(UserDTO.builder()
                    .id("1").username("tester").enterpriseId(1L).build());
            return holder;
        }

        /** UserHolder 的 @Resource 依赖，测试环境用 Mock 顶替。 */
        @Bean
        JwtComponent jwtComponent() {
            return Mockito.mock(JwtComponent.class);
        }
    }

    /** 验证合并后的十个订单接口及双方模型，导出完整离线文档。 */
    @Test
    void shouldExportCompleteOrderContract() throws Exception {
        String content = mockMvc.perform(get("/v3/api-docs"))
                .andExpect(status().isOk()).andReturn().getResponse()
                .getContentAsString(StandardCharsets.UTF_8);
        JsonNode document = objectMapper.readTree(content);
        JsonNode paths = document.path("paths");
        // 公共Swagger配置会写入x-扩展项，统计时只计入真实请求路径。
        long pathCount = java.util.stream.StreamSupport.stream(
                java.util.Spliterators.spliteratorUnknownSize(paths.fieldNames(), 0), false)
                .filter(name -> name.startsWith("/")).count();
        assertThat(pathCount).isEqualTo(10);
        assertThat(paths.path("/order/add-order").has("post")).isTrue();
        assertThat(paths.path("/order/query-order-page").has("post")).isTrue();
        assertThat(paths.path("/order/query-order-detail/{orderId}").has("get")).isTrue();
        JsonNode schemas = document.path("components").path("schemas");
        for (String name : List.of("OrderAddDTO", "OrderGoodsDTO", "OrderPathDTO",
                "OrderPageQuery", "OrderListVO", "OrderDetailVO", "OrderGoodsVO", "OrderPathVO")) {
            assertThat(schemas.has(name)).as("文档应包含模型 %s", name).isTrue();
        }
        assertThat(schemas.path("OrderAddDTO").path("properties").has("enterpriseId")).isFalse();
        assertThat(schemas.path("OrderDetailVO").path("properties").has("pathList")).isTrue();
        JsonNode queryProperties = schemas.path("OrderPageQuery").path("properties");
        assertThat(queryProperties.has("shipperContact")).isTrue();
        assertThat(queryProperties.path("hideCancelFlag").path("default").asBoolean()).isTrue();
        for (String name : List.of("startLoadTime", "endLoadTime", "startUnloadTime", "endUnloadTime")) {
            assertThat(queryProperties.has(name)).as("筛选字段应与订单前端保持一致：%s", name).isTrue();
            assertThat(queryProperties.path(name).path("format").asText()).isEqualTo("date");
        }
        for (String name : List.of("loadTimeStart", "loadTimeEnd", "unloadTimeStart", "unloadTimeEnd")) {
            assertThat(queryProperties.has(name)).as("文档不应保留错误字段：%s", name).isFalse();
        }
        assertThat(queryProperties.path("pageIndex").path("default").asInt()).isEqualTo(1);
        assertThat(queryProperties.path("pageSize").path("default").asInt()).isEqualTo(10);
        JsonNode managerIds = queryProperties.path("managerIdList").path("example");
        assertThat(managerIds.isArray()).isTrue();
        assertThat(managerIds.get(0).asLong()).isEqualTo(1001);
        JsonNode addProperties = schemas.path("OrderAddDTO").path("properties");
        assertThat(addProperties.path("orderType").path("default").asInt()).isEqualTo(1);
        assertThat(addProperties.path("businessTypeCode").path("enum").toString())
                .isEqualTo("[1002998,1002996]");
        assertThat(queryProperties.path("status").path("enum").toString()).isEqualTo("[50,60,70]");
        assertThat(content).contains("新增订单", "获取订单列表", "获取订单详情", "#/components/schemas/OrderGoodsVO");
        assertThat(paths.path("/order/batch-modify-shipper").has("put")).isTrue();
        assertThat(paths.path("/order/export").has("get")).isTrue();
        assertThat(paths.path("/order/import").has("post")).isTrue();
        JsonNode teamSchemas = document.path("components").path("schemas");
        for (String name : List.of("OrderBatchShipperDTO", "OrderImportResultVO", "OrderImportFailVO")) {
            assertThat(teamSchemas.has(name)).as("文档应包含模型 %s", name).isTrue();
        }
        // 导出接口用 @ParameterObject，查询条件展开成 query 参数而不是 schema 组件。
        JsonNode exportParameters = paths.path("/order/export").path("get").path("parameters");
        String exportParameterText = exportParameters.toString();
        assertThat(exportParameterText).contains("pageIndex", "pageSize", "status", "businessTypeCode",
                "startTime", "endTime");
        // @ParameterObject 展开后参数值统一是字符串，枚举也序列化为字符串数组。
        assertThat(exportParameterText).contains("\"enum\":[\"50\",\"60\",\"70\"]");
        assertThat(content).contains("批量修改货主", "导出订单", "导入订单",
                "#/components/schemas/OrderImportResultVO");

        Path output = Path.of("target", "openapi", "j9-order-openapi.json");
        Files.createDirectories(output.getParent());
        Files.writeString(output, objectMapper.writerWithDefaultPrettyPrinter()
                .writeValueAsString(document) + System.lineSeparator(), StandardCharsets.UTF_8);
    }

    /** 验证旧前端分页字段、联系人和默认隐藏行为，避免出现能请求但条件丢失。 */
    @Test
    void shouldBindFrontendPageNumberAndContact() throws Exception {
        OrderPageQuery query = objectMapper.readValue(
                "{\"pageNum\":3,\"pageSize\":20,\"shipperContact\":\"李四\"}", OrderPageQuery.class);
        assertThat(query.getPageIndex()).isEqualTo(3);
        assertThat(query.getShipperContact()).isEqualTo("李四");
        assertThat(query.getHideCancelFlag()).isTrue();
        assertThat(objectMapper.readValue("{\"pageNum\":0}", OrderPageQuery.class).getPageIndex()).isZero();
        mockMvc.perform(post("/order/query-order-page").contentType("application/json")
                        .content("{\"pageNum\":0,\"pageSize\":10}"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
    }

    /** 验证前端时间格式与小数税点，ISO格式同时保持兼容。 */
    @Test
    void shouldAcceptFrontendDateTimesAndDecimalTaxPoint() throws Exception {
        String request = """
                {
                  "shipperId":1001, "scheduleId":1002, "businessTypeCode":1002996,
                  "loadTime":"2026-11-22 09:00:00", "unloadTime":"2026-11-23 09:00:00",
                  "latestPackingTime":"2026-11-22 08:00:00", "taxPoint":9.50,
                  "singleTripReceiveAmount":3600, "singleTripFreightAmount":2800,
                  "goodsList":[{"goodsType":"0100","goodsName":"木材","goodsQuantity":20,"goodsUnit":40}],
                  "pathList":[{"type":2,"province":"410000","provinceName":"河南省","city":"410100","cityName":"郑州市"},
                              {"type":3,"province":"610000","provinceName":"陕西省","city":"610100","cityName":"西安市"}]
                }
                """;
        OrderAddDTO dto = objectMapper.readValue(request, OrderAddDTO.class);
        assertThat(dto.getLoadTime()).isEqualTo(LocalDateTime.of(2026, 11, 22, 9, 0));
        assertThat(dto.getTaxPoint()).isEqualByComparingTo("9.50");
        assertThat(validator.validate(dto)).isEmpty();
        OrderAddDTO iso = objectMapper.readValue(request.replace("2026-11-22 09:00:00", "2026-11-22T09:00:00"),
                OrderAddDTO.class);
        assertThat(iso.getLoadTime()).isEqualTo(dto.getLoadTime());
        mockMvc.perform(post("/order/add-order").contentType("application/json").content(request))
                .andExpect(status().isOk());
        mockMvc.perform(post("/order/add-order").contentType("application/json")
                        .content(request.replace("2026-11-22 09:00:00", "2026-02-30 09:00:00")))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
        dto.setTaxPoint(new BigDecimal("9.501"));
        assertThat(validator.validate(dto)).anyMatch(v -> v.getPropertyPath().toString().equals("taxPoint"));
    }

    /** 验证分页列表兼容字段、货物行键和展示时间，不依赖数据库构造业务响应。 */
    @Test
    void shouldExposeFrontendResponseProperties() throws Exception {
        PageDTO<OrderListVO> page = new PageDTO<>();
        page.setRows(List.of(new OrderListVO()));
        JsonNode result = objectMapper.valueToTree(page);
        assertThat(result.path("rows").size()).isEqualTo(1);
        assertThat(result.has("list")).isFalse();
        OrderGoodsVO goods = new OrderGoodsVO();
        goods.setOrderGoodsId(190002L);
        assertThat(objectMapper.valueToTree(goods).path("goodsId").asLong()).isEqualTo(190002L);
        OrderDetailVO detail = new OrderDetailVO();
        detail.setLoadTime(LocalDateTime.of(2026, 11, 22, 9, 0));
        detail.setTaxPoint(new BigDecimal("9.50"));
        JsonNode response = objectMapper.valueToTree(detail);
        assertThat(response.path("loadTime").asText()).isEqualTo("2026-11-22 09:00:00");
        assertThat(response.path("taxPoint").decimalValue()).isEqualByComparingTo("9.50");
    }

    /** 验证前端装卸货日期筛选参数能绑定至查询模型，并保持原字段名输出。 */
    @Test
    void shouldBindFrontendLoadingAndUnloadingFilters() throws Exception {
        String request = """
                {
                  "pageIndex": 1,
                  "pageSize": 10,
                  "startLoadTime": "2026-11-01",
                  "endLoadTime": "2026-11-02",
                  "startUnloadTime": "2026-11-03",
                  "endUnloadTime": "2026-11-04"
                }
                """;
        OrderPageQuery query = objectMapper.readValue(request, OrderPageQuery.class);
        assertThat(query.getStartLoadTime()).isEqualTo(LocalDate.of(2026, 11, 1));
        assertThat(query.getEndLoadTime()).isEqualTo(LocalDate.of(2026, 11, 2));
        assertThat(query.getStartUnloadTime()).isEqualTo(LocalDate.of(2026, 11, 3));
        assertThat(query.getEndUnloadTime()).isEqualTo(LocalDate.of(2026, 11, 4));
        assertThat(validator.validate(query)).isEmpty();
        JsonNode serialized = objectMapper.valueToTree(query);
        assertThat(serialized.has("startLoadTime")).isTrue();
        assertThat(serialized.has("loadTimeStart")).isFalse();
        mockMvc.perform(post("/order/query-order-page").contentType("application/json").content(request))
                .andExpect(status().isOk());
    }

    /** 验证分页默认值和嵌套货物校验，防止只标注了文档而未启用参数校验。 */
    @Test
    void shouldValidateRequestsAndPagingDefaults() throws Exception {
        OrderPageQuery query = new OrderPageQuery();
        assertThat(query.getPageIndex()).isEqualTo(1);
        assertThat(query.getPageSize()).isEqualTo(10);
        assertThat(validator.validate(query)).isEmpty();
        OrderAddDTO dto = new OrderAddDTO();
        assertThat(dto.getOrderType()).isEqualTo(1);
        dto.setGoodsList(List.of(new OrderGoodsDTO()));
        assertThat(validator.validate(dto)).anyMatch(v -> v.getPropertyPath().toString().startsWith("goodsList[0]"));
        mockMvc.perform(post("/order/add-order").contentType("application/json").content("{}"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
        mockMvc.perform(post("/order/query-order-page").contentType("application/json")
                        .content("{\"pageIndex\":0,\"pageSize\":0}"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
        mockMvc.perform(get("/order/query-order-detail/190001")).andExpect(status().isOk());
    }
    /** 验证分页默认值与批量修改货主、导入接口的参数校验真正生效。 */
    @Test
    void shouldValidateTeamRequests() throws Exception {
        OrderPageQuery query = new OrderPageQuery();
        assertThat(query.getPageIndex()).isEqualTo(1);
        assertThat(query.getPageSize()).isEqualTo(10);
        mockMvc.perform(put("/order/batch-modify-shipper").contentType("application/json").content("{}"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
        mockMvc.perform(get("/order/export")).andExpect(status().isOk());
        mockMvc.perform(multipart("/order/import")).andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
    }


    /** 保留接口实现关系，API仅定义签名，Controller不启用方法级代理校验。 */
    @Test
    void shouldKeepApiSignaturesConsistent() throws Exception {
        assertThat(OrderApis.class.isAssignableFrom(OrderController.class)).isTrue();
        assertThat(OrderController.class.isAnnotationPresent(
                org.springframework.validation.annotation.Validated.class)).isFalse();
        for (java.lang.reflect.Method contract : OrderApis.class.getDeclaredMethods()) {
            java.lang.reflect.Method endpoint = OrderController.class.getMethod(
                    contract.getName(), contract.getParameterTypes());
            assertThat(endpoint.getGenericReturnType()).isEqualTo(contract.getGenericReturnType());
            for (java.lang.reflect.Parameter parameter : endpoint.getParameters()) {
                if (parameter.isAnnotationPresent(org.springframework.web.bind.annotation.RequestBody.class)
                        || parameter.isAnnotationPresent(org.springdoc.core.annotations.ParameterObject.class)) {
                    assertThat(parameter.isAnnotationPresent(jakarta.validation.Valid.class))
                            .as("对象入口必须启用Valid：%s", endpoint.getName()).isTrue();
                }
            }
            for (java.lang.annotation.Annotation[] annotations : contract.getParameterAnnotations()) {
                assertThat(annotations).isEmpty();
            }
            for (java.lang.annotation.Annotation[] annotations : endpoint.getParameterAnnotations()) {
                for (java.lang.annotation.Annotation annotation : annotations) {
                    assertThat(annotation.annotationType().isAnnotationPresent(jakarta.validation.Constraint.class))
                            .as("原始参数约束应改为手动检查").isFalse();
                }
            }
        }
    }

    /** 数值边界由Controller检查，类型转换错误仍由全局异常处理。 */
    @Test
    void shouldReturnUnifiedDetailIdErrors() throws Exception {
        for (String id : List.of("0", "-1")) {
            mockMvc.perform(get("/order/query-order-detail/" + id))
                    .andExpect(status().isOk())
                    .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()))
                    .andExpect(jsonPath("$.message").isNotEmpty());
        }
        // 转换异常进入原版公共处理器的兜底分支，不在订单模块改变其错误码。
        for (String id : List.of("abc", "9223372036854775808")) {
            mockMvc.perform(get("/order/query-order-detail/" + id)).andExpect(status().isOk())
                    .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
        }
        mockMvc.perform(put("/order/cancel-order/0")).andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
        mockMvc.perform(get("/order/query-order-detail/190001")).andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.SUCCESS.getCode()));
    }

    /** 对象字段校验复用原版公共处理器，合法请求仍可进入Controller。 */
    @Test
    void shouldValidateOrderRequestsThroughGlobalHandler() throws Exception {
        String valid = """
                {
                  "shipperId":1001, "scheduleId":1002, "businessTypeCode":1002996,
                  "loadTime":"2026-11-22 09:00:00", "unloadTime":"2026-11-23 09:00:00",
                  "latestPackingTime":"2026-11-22 08:00:00", "taxPoint":9.50,
                  "singleTripReceiveAmount":3600, "singleTripFreightAmount":2800,
                  "goodsList":[{"goodsType":"0100","goodsName":"木材","goodsQuantity":20,"goodsUnit":40}],
                  "pathList":[{"type":2,"province":"410000","provinceName":"河南省","city":"410100","cityName":"郑州市"},
                              {"type":3,"province":"610000","provinceName":"陕西省","city":"610100","cityName":"西安市"}]
                }
                """;
        for (String input : List.of(valid.replace("1002996", "999"),
                valid.replace("1002996", "1002998"),
                valid.replace("\"shipperId\":1001", "\"orderType\":2,\"shipperId\":1001"),
                valid.replace("\"goodsUnit\":40", "\"goodsUnit\":99"),
                valid.replace("\"type\":2", "\"type\":99"),
                valid.replace("\"province\":\"410000\"", "\"province\":\"\""),
                valid.replace("\"pathList\":[{", "\"pathList\":[null,{"),
                valid.replace("2026-11-23 09:00:00", "2026-11-21 09:00:00"))) {
            mockMvc.perform(post("/order/add-order").contentType("application/json").content(input))
                    .andExpect(status().isOk())
                    .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
        }
        mockMvc.perform(post("/order/add-order").contentType("application/json").content(valid))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.SUCCESS.getCode()));
        mockMvc.perform(post("/order/query-order-page").contentType("application/json").content("{}"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.SUCCESS.getCode()));
    }

    /** 列表编码与日期区间校验不应成为系统异常。 */
    @Test
    void shouldRejectInvalidQueryRangesAndCodes() throws Exception {
        for (String input : List.of(
                "{\"status\":999}",
                "{\"managerIdList\":[-1]}",
                "{\"startLoadTime\":\"2026-11-23\",\"endLoadTime\":\"2026-11-22\"}",
                "{\"startTime\":\"2026-11-23\",\"endTime\":\"2026-11-22\"}")) {
            mockMvc.perform(post("/order/query-order-page").contentType("application/json").content(input))
                    .andExpect(status().isOk())
                    .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
        }
    }

    /** 请求体解析失败沿用原版公共兜底处理，不为此修改公共异常处理器。 */
    @Test
    void shouldPreserveExistingMalformedBodyHandling() throws Exception {
        for (String input : List.of("", "{", "{\"loadTime\":\"invalid-date\"}")) {
            mockMvc.perform(post("/order/add-order").contentType("application/json").content(input))
                    .andExpect(status().isOk())
                    .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
        }
    }

    /** ParameterObject查询对象通过Valid触发绑定校验，无须类级Validated。 */
    @Test
    void shouldHandleQueryParameterErrors() throws Exception {
        mockMvc.perform(get("/order/export?pageIndex=0")).andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
    }

}
