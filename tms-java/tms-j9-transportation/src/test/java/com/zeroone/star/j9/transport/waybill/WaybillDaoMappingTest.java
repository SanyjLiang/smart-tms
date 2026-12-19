package com.zeroone.star.j9.transport.waybill;

import com.zeroone.star.j9.transport.waybill.entity.PayOrderCostDO;
import com.zeroone.star.j9.transport.waybill.entity.PayOrderDO;
import com.zeroone.star.j9.transport.waybill.entity.PayOrderReceiveDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillCostDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillReceiveCostDO;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillFeeMapper;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillMapper;
import org.apache.ibatis.builder.xml.XMLMapperBuilder;
import org.apache.ibatis.io.Resources;
import org.apache.ibatis.mapping.BoundSql;
import org.apache.ibatis.mapping.MappedStatement;
import org.apache.ibatis.scripting.defaults.DefaultParameterHandler;
import org.apache.ibatis.session.Configuration;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.math.BigDecimal;
import java.sql.PreparedStatement;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

import static org.assertj.core.api.Assertions.assertThat;
import static org.mockito.Mockito.mock;
import static org.mockito.Mockito.verify;

/** 无数据库时仍检查全部映射、动态SQL边界及参数绑定；不代替MySQL执行测试。 */
class WaybillDaoMappingTest {
    private Configuration configuration;
    private static final List<Class<?>> MAPPERS = List.of(WaybillMapper.class, WaybillFeeMapper.class);

    static Configuration loadConfiguration() throws Exception {
        Configuration config = new Configuration();
        for (Class<?> mapper : MAPPERS) {
            String resource = "mapper/waybill/" + mapper.getSimpleName() + ".xml";
            try (var input = Resources.getResourceAsStream(resource)) {
                new XMLMapperBuilder(input, config, resource, config.getSqlFragments()).parse();
            }
        }
        return config;
    }

    @BeforeEach
    void initialize() throws Exception {
        configuration = loadConfiguration();
    }

    @Test
    void everyDaoMethodHasOneMappedStatementAndParameterizedSql() throws Exception {
        Map<String, Object> params = parameters();
        int count = 0;
        for (Class<?> mapper : MAPPERS) {
            assertThat(mapper.isInterface()).isTrue();
            for (var method : mapper.getDeclaredMethods()) {
                String id = mapper.getName() + "." + method.getName();
                assertThat(configuration.hasStatement(id)).as(id).isTrue();
                MappedStatement statement = configuration.getMappedStatement(id);
                BoundSql bound = statement.getBoundSql(params);
                assertThat(bound.getSql()).doesNotContain("${");
                assertThat(bound.getSql()).doesNotContainPattern("(?i)select\\s+\\*");
                assertThat(bound.getParameterMappings()).as(id).isNotEmpty();
                new DefaultParameterHandler(statement, params, bound).setParameters(mock(PreparedStatement.class));
                count++;
            }
        }
        assertThat(count).isEqualTo(68);
    }

    @Test
    void lockingReadsMustReachDatabaseRatherThanReuseCachedResults() {
        int locks = 0;
        for (Class<?> mapper : MAPPERS) {
            for (var method : mapper.getDeclaredMethods()) {
                if (method.getName().endsWith("ForUpdate")) {
                    MappedStatement statement = configuration.getMappedStatement(mapper.getName() + "." + method.getName());
                    assertThat(statement.isFlushCacheRequired()).as(method.getName()).isTrue();
                    assertThat(statement.isUseCache()).as(method.getName()).isFalse();
                    assertThat(statement.getBoundSql(parameters()).getSql()).contains("FOR UPDATE");
                    locks++;
                }
            }
        }
        assertThat(locks).isEqualTo(12);
    }

    @Test
    void emptyOrNullBatchCanNeverBecomeUnboundedUpdate() {
        for (Object items : new Object[]{null, List.of()}) {
            for (String method : List.of("updatePayableCosts", "updateReceiveCosts")) {
                Map<String, Object> params = parameters();
                params.put("items", items);
                BoundSql bound = configuration.getMappedStatement(WaybillFeeMapper.class.getName() + "." + method).getBoundSql(params);
                assertThat(bound.getSql()).contains("WHERE 1 = 0").doesNotContain("IN ()");
                assertThat(bound.getParameterMappings()).isEmpty();
            }
        }
    }

    @Test
    void batchRetainsTenantWaybillAndDetailFiltersAndCanClearRemark() throws Exception {
        for (String method : List.of("updatePayableCosts", "updateReceiveCosts")) {
            Map<String, Object> params = parameters();
            List<?> items = method.equals("updatePayableCosts")
                    ? List.of(payable(11L, "1.1234", null), payable(12L, "0.0000", "备注"))
                    : List.of(receivable(21L), receivable(22L));
            params.put("items", items);
            MappedStatement statement = configuration.getMappedStatement(WaybillFeeMapper.class.getName() + "." + method);
            BoundSql bound = statement.getBoundSql(params);
            assertThat(bound.getSql()).contains("w.waybill_id = ?", "w.enterprise_id = ?", "IN", "CASE");
            PreparedStatement jdbc = mock(PreparedStatement.class);
            new DefaultParameterHandler(statement, params, bound).setParameters(jdbc);
            verify(jdbc).setNull(6, java.sql.Types.VARCHAR);
        }
    }

    private static Map<String, Object> parameters() {
        Map<String, Object> params = new HashMap<>();
        params.put("enterpriseId", 1L);
        params.put("businessName", "付款单号");
        params.put("serialNumberId", 7L);
        params.put("recordDate", java.time.LocalDate.now());
        params.put("now", java.time.LocalDateTime.now());
        params.put("lastNumber", 1L);
        params.put("number", "TFK202612020001");
        params.put("scheduleFlag", false);
        params.put("waybillId", 1L);
        params.put("orderId", 1L);
        params.put("waybillIds", List.of(1L));
        params.put("ids", List.of(1L));
        params.put("orderIds", List.of(1L));
        params.put("receiveOrderIds", List.of(1L));
        params.put("bankId", 1L);
        params.put("oilCardId", 1L);
        params.put("payOrderId", 1L);
        params.put("payOrderType", 0);
        params.put("flowInstanceId", 1L);
        params.put("expectedStatus", 20);
        WaybillDO waybill = new WaybillDO();
        waybill.setWaybillId(1L);
        params.put("waybill", waybill);
        PayOrderDO order = new PayOrderDO();
        order.setPayOrderId(1L);
        order.setWaybillId(1L);
        order.setPayOrderType(0);
        params.put("order", order);
        params.put("cost", new PayOrderCostDO());
        params.put("receive", new PayOrderReceiveDO());
        // 两种批更新均只使用各自ID；此Map便于逐一验证所有动态语句的参数访问。
        Map<String, Object> item = new HashMap<>();
        item.put("waybillCostId", 11L);
        item.put("payOrderCostId", 31L);
        item.put("waybillReceiveCostId", 21L);
        item.put("costAmount", BigDecimal.ONE);
        item.put("remark", null);
        params.put("items", List.of(item));
        return params;
    }

    static WaybillCostDO payable(Long id, String amount, String remark) {
        WaybillCostDO item = new WaybillCostDO();
        item.setWaybillCostId(id);
        item.setCostAmount(new BigDecimal(amount));
        item.setRemark(remark);
        return item;
    }

    private static WaybillReceiveCostDO receivable(Long id) {
        WaybillReceiveCostDO item = new WaybillReceiveCostDO();
        item.setWaybillReceiveCostId(id);
        item.setCostAmount(BigDecimal.ONE);
        return item;
    }
}
