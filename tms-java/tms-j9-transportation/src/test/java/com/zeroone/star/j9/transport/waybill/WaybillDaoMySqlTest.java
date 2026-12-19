package com.zeroone.star.j9.transport.waybill;

import com.zeroone.star.j9.transport.waybill.entity.*;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillFeeMapper;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillMapper;
import com.zeroone.star.project.config.mybatis.MybatisPlusConfig;
import org.apache.ibatis.session.SqlSession;
import org.apache.ibatis.session.SqlSessionFactoryBuilder;
import org.apache.ibatis.mapping.Environment;
import org.apache.ibatis.datasource.unpooled.UnpooledDataSource;
import org.apache.ibatis.transaction.jdbc.JdbcTransactionFactory;
import org.apache.ibatis.executor.statement.StatementHandler;
import org.apache.ibatis.plugin.Interceptor;
import org.apache.ibatis.plugin.Intercepts;
import org.apache.ibatis.plugin.Invocation;
import org.apache.ibatis.plugin.Signature;
import org.apache.ibatis.reflection.SystemMetaObject;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.yaml.snakeyaml.Yaml;

import java.math.BigDecimal;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.charset.StandardCharsets;
import java.io.InputStreamReader;
import java.sql.Connection;
import java.sql.DriverManager;
import java.sql.Types;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Properties;

import static org.assertj.core.api.Assertions.assertThat;
import static org.assertj.core.api.Assertions.assertThatThrownBy;
import static org.junit.jupiter.api.Assumptions.assumeTrue;

/**
 * 真实MySQL数据层自测。只在当前连接内创建带dao_test_前缀的临时表，关闭连接即删除；
 * 不写真实业务表。不证明Service事务代理、跨连接并发或审批联动正确。
 */
class WaybillDaoMySqlTest {
    private static final List<String> TABLES = List.of("t_order", "t_waybill", "t_waybill_cost",
            "t_waybill_receive_cost", "t_pay_order", "t_pay_order_cost", "t_pay_order_receive",
            "t_driver_bank", "t_fleet_bank", "t_oil_card");
    private Connection connection;
    private SqlSession session;
    private WaybillMapper waybills;
    private WaybillFeeMapper fees;

    @BeforeEach
    void initialize() throws Exception {
        String configPath = System.getProperty("waybill.dao.test.config", System.getenv("TMS_DAO_TEST_CONFIG"));
        assumeTrue(configPath != null && !configPath.isBlank(), "缺少仓库外JDBC配置；未运行MySQL测试");
        Properties jdbc = new Properties();
        try (var input = Files.newInputStream(Path.of(configPath))) {
            if (configPath.endsWith(".yaml") || configPath.endsWith(".yml")) {
                Map<?, ?> datasource = findDatasource(new Yaml().load(input));
                assertThat(datasource).as("配置中须有zo_tms的MySQL数据源").isNotNull();
                jdbc.setProperty("url", String.valueOf(datasource.get("url")));
                jdbc.setProperty("username", String.valueOf(datasource.get("username")));
                jdbc.setProperty("password", String.valueOf(datasource.get("password")));
            } else {
                jdbc.load(new InputStreamReader(input, StandardCharsets.UTF_8));
            }
        }
        connection = DriverManager.getConnection(jdbc.getProperty("url"), jdbc.getProperty("username"), jdbc.getProperty("password"));
        assertThat(connection.getMetaData().getDatabaseProductName()).isEqualTo("MySQL");
        String database = connection.getCatalog();
        assertThat(database).matches("[a-zA-Z0-9_]+");
        try (var statement = connection.createStatement()) {
            statement.execute("SET SESSION sql_mode = 'STRICT_TRANS_TABLES,NO_ENGINE_SUBSTITUTION'");
            for (String table : TABLES) {
                statement.execute("CREATE TEMPORARY TABLE `dao_test_" + table + "` LIKE `" + database + "`.`" + table + "`");
            }
        }
        connection.setAutoCommit(false);
        var configuration = WaybillDaoMappingTest.loadConfiguration();
        configuration.addInterceptor(new MybatisPlusConfig().mybatisPlusInterceptor());
        configuration.addInterceptor(new TemporaryTableInterceptor());
        configuration.setEnvironment(new Environment("dao-test", new JdbcTransactionFactory(),
                new UnpooledDataSource("com.mysql.cj.jdbc.Driver", jdbc.getProperty("url"),
                        jdbc.getProperty("username"), jdbc.getProperty("password"))));
        session = new SqlSessionFactoryBuilder().build(configuration).openSession(connection);
        waybills = session.getMapper(WaybillMapper.class);
        fees = session.getMapper(WaybillFeeMapper.class);
        seed();
    }

    @AfterEach
    void close() throws Exception {
        try {
            if (connection != null && !connection.isClosed() && !connection.getAutoCommit()) connection.rollback();
        } finally {
            if (session != null) session.close();
            if (connection != null && !connection.isClosed()) connection.close();
        }
    }

    @Test
    void scopedReadsAndCurrentReadsMapExistingDos() {
        assertThat(waybills.selectOperationWaybill(101L, 1L).getDriverId()).isEqualTo(301L);
        assertThat(waybills.selectOperationWaybill(101L, 2L)).isNull();
        assertThat(waybills.selectWaybillForUpdate(101L, 1L).getSettleType()).isEqualTo(10);
        assertThat(waybills.selectWaybillForUpdate(999L, 1L)).isNull();
        assertThat(waybills.selectOrderForUpdate(201L, 1L).getTaxPoint()).isEqualByComparingTo("9");
        assertThat(waybills.selectOrderForUpdate(201L, 2L)).isNull();
        assertThat(fees.selectPayableCosts(101L, 1L)).hasSize(3);
        assertThat(fees.selectPayableCostsForUpdate(101L, 1L)).hasSize(3);
        assertThat(fees.selectReceiveCosts(101L, 1L)).hasSize(2);
        assertThat(fees.selectReceiveCostsForUpdate(101L, 1L)).hasSize(2);
        assertThat(fees.selectPayableCosts(101L, 2L)).isEmpty();
        assertThat(fees.selectReceiveCostsForUpdate(101L, 2L)).isEmpty();
        assertThat(waybills.selectOperationWaybill(null, 1L)).isNull();
        assertThat(waybills.selectOperationWaybill(101L, null)).isNull();
    }

    @Test
    void batchUpdatesOnlyAllowedColumnsWithinTenantAndWaybill() {
        WaybillCostDO item = WaybillDaoMappingTest.payable(401L, "1.1234", null);
        item.setCostItemCategory(15);
        item.setPaidCostAmount(new BigDecimal("999"));
        WaybillCostDO foreignItem = WaybillDaoMappingTest.payable(404L, "999", "不得写入");
        assertThat(fees.updatePayableCosts(101L, 2L, List.of(item))).isZero();
        assertThat(fees.updatePayableCosts(101L, 1L, List.of(item, foreignItem))).isEqualTo(1);
        var saved = fees.selectPayableCosts(101L, 1L).get(0);
        assertThat(saved.getCostAmount()).isEqualByComparingTo("1.1234");
        assertThat(saved.getRemark()).isNull();
        assertThat(saved.getCostItemCategory()).isEqualTo(1);
        assertThat(saved.getPaidCostAmount()).isEqualByComparingTo("0");
        assertThat(fees.selectPayableCosts(102L, 2L).get(0).getCostAmount()).isEqualByComparingTo("7");
        WaybillReceiveCostDO receive = new WaybillReceiveCostDO();
        receive.setWaybillReceiveCostId(501L);
        receive.setCostAmount(new BigDecimal("0.0000"));
        assertThat(fees.updateReceiveCosts(101L, 2L, List.of(receive))).isZero();
        assertThat(fees.updateReceiveCosts(101L, 1L, List.of(receive))).isEqualTo(1);
        assertThat(fees.selectReceiveCosts(101L, 1L).get(0).getCostAmount()).isEqualByComparingTo("0");
    }

    @Test
    void emptyBatchesAndCancelledWaybillCannotWrite() throws Exception {
        assertThat(fees.updatePayableCosts(101L, 1L, null)).isZero();
        assertThat(fees.updatePayableCosts(101L, 1L, List.of())).isZero();
        assertThat(fees.updateReceiveCosts(101L, 1L, null)).isZero();
        assertThat(fees.updateReceiveCosts(101L, 1L, List.of())).isZero();
        execute("UPDATE t_waybill SET waybill_status=50 WHERE waybill_id=101");
        assertThat(fees.updatePayableCosts(101L, 1L, List.of(WaybillDaoMappingTest.payable(401L, "9", "x")))).isZero();
        assertThat(fees.insertPayOrder(order(601L, 0), 1L)).isZero();
    }

    @Test
    void applicationUsesTrustedWaybillAndSnapshotData() throws Exception {
        PayOrderDO cash = order(601L, 0);
        cash.setDriverId(999L);
        cash.setOrderId(999L);
        assertThat(fees.insertPayOrder(cash, 2L)).isZero();
        assertThat(fees.insertPayOrder(cash, 1L)).isEqualTo(1);
        assertThat(number("SELECT driver_id FROM t_pay_order WHERE pay_order_id=601")).isEqualTo(301L);
        assertThat(number("SELECT order_id FROM t_pay_order WHERE pay_order_id=601")).isEqualTo(201L);
        assertThat(number("SELECT paid_total_amount FROM t_pay_order WHERE pay_order_id=601")).isZero();
        assertThat(number("SELECT verification_flag FROM t_pay_order WHERE pay_order_id=601")).isZero();
        var snapshot = new PayOrderCostDO();
        snapshot.setPayOrderCostId(701L);
        snapshot.setPayOrderId(601L);
        snapshot.setWaybillCostId(401L);
        snapshot.setCostAmount(new BigDecimal("99999"));
        assertThat(fees.insertPayOrderCosts(snapshot.getPayOrderId(), List.of(snapshot), 2L)).isZero();
        assertThat(fees.insertPayOrderCosts(snapshot.getPayOrderId(), List.of(snapshot), 1L)).isEqualTo(1);
        assertThat(number("SELECT cost_amount FROM t_pay_order_cost WHERE pay_order_cost_id=701")).isEqualTo(1000L);
        snapshot.setPayOrderCostId(702L);
        snapshot.setWaybillCostId(403L);
        assertThat(fees.insertPayOrderCosts(snapshot.getPayOrderId(), List.of(snapshot), 1L)).isZero();
        snapshot.setWaybillCostId(404L);
        assertThat(fees.insertPayOrderCosts(snapshot.getPayOrderId(), List.of(snapshot), 1L)).isZero();
        PayOrderReceiveDO bank = fees.selectDriverBank(101L, 1L, 801L);
        bank.setPayOrderReceiveId(901L);
        bank.setPayOrderId(601L);
        assertThat(fees.insertPayOrderReceive(bank, 2L)).isZero();
        assertThat(fees.insertPayOrderReceive(bank, 1L)).isEqualTo(1);
        assertThatThrownBy(() -> fees.insertPayOrderReceive(bank, 1L)).isInstanceOf(RuntimeException.class);
        assertThat(fees.updateFlowInstanceId(601L, 2L, 1001L)).isZero();
        assertThat(fees.updateFlowInstanceId(601L, 1L, 0L)).isZero();
        assertThat(fees.updateFlowInstanceId(601L, 1L, 1001L)).isEqualTo(1);
        assertThat(fees.updateFlowInstanceId(601L, 1L, 1002L)).isZero();
        assertThat(fees.selectActivePayOrdersForUpdate(101L, 2L)).isEmpty();
        execute("UPDATE t_pay_order SET pay_order_status=25 WHERE pay_order_id=601");
        assertThat(fees.selectActivePayOrdersForUpdate(101L, 1L)).hasSize(1);
        assertThat(waybills.updateCancelStatus(101L, 1L, 20)).isZero();
        execute("UPDATE t_pay_order SET pay_order_status=50 WHERE pay_order_id=601");
        session.clearCache();
        assertThat(fees.selectActivePayOrdersForUpdate(101L, 1L)).isEmpty();
    }

    @Test
    void accountReadsEnforceOwnerTenantAndUsability() throws Exception {
        assertThat(fees.selectDriverBank(101L, 1L, 801L).getReceiveAccountName()).isEqualTo("test");
        assertThat(fees.selectDriverBank(101L, 2L, 801L)).isNull();
        assertThat(fees.selectDriverBank(101L, 1L, 802L)).isNull();
        assertThat(fees.selectFleetBank(101L, 1L, 803L)).isNull();
        execute("UPDATE t_waybill SET settle_type=20 WHERE waybill_id=101");
        session.clearCache();
        assertThat(fees.selectFleetBank(101L, 1L, 803L)).isNotNull();
        assertThat(fees.selectDriverBank(101L, 1L, 801L)).isNull();
        execute("UPDATE t_fleet_bank SET deleted_flag=1 WHERE bank_id=803");
        session.clearCache();
        assertThat(fees.selectFleetBank(101L, 1L, 803L)).isNull();
        assertThat(fees.selectUsableOilCardForUpdate(1001L, 1L)).isEqualTo(1001L);
        assertThat(fees.selectUsableOilCardForUpdate(1001L, 2L)).isNull();
        execute("UPDATE t_oil_card SET disabled_flag=1 WHERE oil_card_id=1001");
        session.clearCache();
        assertThat(fees.selectUsableOilCardForUpdate(1001L, 1L)).isNull();
        execute("UPDATE t_oil_card SET disabled_flag=0, type=1 WHERE oil_card_id=1001");
        session.clearCache();
        assertThat(fees.selectUsableOilCardForUpdate(1001L, 1L)).isNull();
        execute("UPDATE t_oil_card SET type=2, deleted_flag=1 WHERE oil_card_id=1001");
        assertThat(fees.selectUsableOilCardForUpdate(1001L, 1L)).isNull();
    }

    @Test
    void oilSnapshotsAndConditionalWaybillUpdatesWork() throws Exception {
        assertThat(fees.insertPayOrder(order(602L, 10), 1L)).isEqualTo(1);
        PayOrderCostDO cost = new PayOrderCostDO();
        cost.setPayOrderCostId(703L);
        cost.setPayOrderId(602L);
        cost.setWaybillCostId(403L);
        assertThat(fees.insertPayOrderCosts(cost.getPayOrderId(), List.of(cost), 1L)).isEqualTo(1);
        PayOrderReceiveDO bank = new PayOrderReceiveDO();
        bank.setPayOrderReceiveId(902L);
        bank.setPayOrderId(602L);
        assertThat(fees.insertPayOrderReceive(bank, 1L)).isZero();
        WaybillDO update = new WaybillDO();
        update.setWaybillId(101L);
        update.setReceiveAmount(new BigDecimal("1800"));
        update.setPayableAmount(new BigDecimal("1400"));
        update.setPayableCashAmount(new BigDecimal("1100"));
        update.setPayableOilCardAmount(new BigDecimal("300"));
        update.setProfitAmount(new BigDecimal("251.38"));
        assertThat(waybills.updateCostSummary(update, 2L)).isZero();
        assertThat(waybills.updateCostSummary(update, 1L)).isEqualTo(1);
        update.setCashPayStatus(0);
        update.setOilCardPayStatus(10);
        update.setPayStatus(10);
        assertThat(waybills.updatePayStatus(update, 2L)).isZero();
        assertThat(waybills.updatePayStatus(update, 1L)).isEqualTo(1);
        assertThat(number("SELECT driver_id FROM t_waybill WHERE waybill_id=101")).isEqualTo(301L);
        assertThat(waybills.updateCancelStatus(103L, 1L, 30)).isZero();
        execute("UPDATE t_waybill SET submit_receive_flag=1 WHERE waybill_id=103");
        assertThat(waybills.updateCancelStatus(103L, 1L, 20)).isZero();
        execute("UPDATE t_waybill SET submit_receive_flag=0 WHERE waybill_id=103");
        assertThat(waybills.updateCancelStatus(103L, 2L, 20)).isZero();
        assertThat(waybills.updateCancelStatus(103L, 1L, 20)).isEqualTo(1);
        assertThat(waybills.updateCancelStatus(103L, 1L, 50)).isZero();
        assertThat(waybills.selectWaybillForUpdate(103L, 1L).getWaybillStatus()).isEqualTo(50);
    }

    @Test
    void jdbcRollbackRemovesAllTestRowsAndStrictSqlRejectsOverflow() throws Exception {
        assertThat(fees.insertPayOrder(order(601L, 0), 1L)).isEqualTo(1);
        assertThatThrownBy(() -> fees.updatePayableCosts(101L, 1L,
                List.of(WaybillDaoMappingTest.payable(401L, "10000000000000000.0000", null))))
                .isInstanceOf(RuntimeException.class);
        session.rollback(true);
        assertThat(number("SELECT COUNT(1) FROM t_pay_order")).isZero();
        assertThat(number("SELECT COUNT(1) FROM t_waybill_cost")).isZero();
    }

    @Test
    void bulkSnapshotsCopyOnlyTrustedSourceValuesAndHandleEmptyCollections() throws Exception {
        assertThat(fees.insertPayOrder(order(601L, 0), 1L)).isEqualTo(1);
        assertThat(fees.insertPayOrderCosts(601L, null, 1L)).isZero();
        assertThat(fees.insertPayOrderCosts(601L, List.of(), 1L)).isZero();
        var first = snapshot(701L, 401L);
        var second = snapshot(702L, 402L);
        first.setCostAmount(new BigDecimal("999999"));
        first.setCostItemName("不得复制");
        assertThat(fees.insertPayOrderCosts(601L, List.of(first, second), 2L)).isZero();
        assertThat(fees.insertPayOrderCosts(601L, List.of(first, second), 1L)).isEqualTo(2);
        assertThat(number("SELECT SUM(cost_amount) FROM t_pay_order_cost WHERE pay_order_id=601")).isEqualTo(1100);
        assertThat(number("SELECT COUNT(1) FROM t_pay_order_cost WHERE cost_item_name='不得复制'")).isZero();
        assertThatThrownBy(() -> fees.insertPayOrderCosts(601L, List.of(first, second), 1L))
                .isInstanceOf(RuntimeException.class);
    }

    private PayOrderCostDO snapshot(long id, long sourceId) {
        PayOrderCostDO value = new PayOrderCostDO();
        value.setPayOrderCostId(id);
        value.setWaybillCostId(sourceId);
        return value;
    }

    private PayOrderDO order(long id, int type) {
        PayOrderDO order = new PayOrderDO();
        order.setPayOrderId(id);
        order.setPayOrderNumber("DAO-TEST-" + id);
        order.setWaybillId(101L);
        order.setPayOrderType(type);
        if (type == 10) order.setOilCardId(1001L);
        order.setPayableTotalAmount(new BigDecimal(type == 0 ? "1100" : "300"));
        order.setAuditStatus(1);
        order.setCreateUserId(1L);
        order.setCreateUserName("dao-test");
        return order;
    }

    private static Map<?, ?> findDatasource(Object node) {
        if (node instanceof Map<?, ?> map) {
            Object url = map.get("url");
            if (url instanceof String value && value.startsWith("jdbc:mysql:")
                    && value.matches(".*[/]zo_tms(?:[?].*)?")) return map;
            for (Object child : map.values()) {
                Map<?, ?> result = findDatasource(child);
                if (result != null) return result;
            }
        }
        return null;
    }

    private void seed() throws Exception {
        insert("t_order", Map.of("order_id", 201L, "enterprise_id", 1L, "tax_point", 9));
        for (long id : new long[]{101L, 102L, 103L}) {
            Map<String, Object> waybill = new LinkedHashMap<>(Map.of("waybill_id", id, "order_id", 201L, "enterprise_id", id == 102 ? 2L : 1L,
                    "driver_id", 301L, "vehicle_id", 302L, "fleet_id", 303L, "waybill_status", 20,
                    "audit_status", 3, "settle_type", 10, "submit_receive_flag", 0));
            waybill.put("waybill_number", "DAO-TEST-" + id);
            insert("t_waybill", waybill);
        }
        for (int i = 0; i < 4; i++) {
            insert("t_waybill_cost", Map.of("waybill_cost_id", 401L + i, "waybill_id", i == 3 ? 102L : 101L,
                    "cost_item_category", new int[]{1, 10, 15, 1}[i], "cost_item_type", 1,
                    "cost_amount", new BigDecimal(new String[]{"1000", "100", "300", "7"}[i]), "remark", "old"));
        }
        for (int i = 0; i < 2; i++) {
            insert("t_waybill_receive_cost", Map.of("waybill_receive_cost_id", 501L + i, "waybill_id", 101L,
                    "cost_item_category", 1, "cost_item_type", 2, "cost_amount", new BigDecimal("900")));
        }
        insert("t_driver_bank", Map.of("bank_id", 801L, "driver_id", 301L));
        insert("t_driver_bank", Map.of("bank_id", 802L, "driver_id", 999L));
        insert("t_fleet_bank", Map.of("bank_id", 803L, "fleet_id", 303L));
        insert("t_oil_card", Map.of("oil_card_id", 1001L, "enterprise_id", 1L, "type", 2));
    }

    /** 从真实表元数据补齐与本测试无关的必填列；不硬编码另一份DDL。 */
    private void insert(String table, Map<String, Object> values) throws Exception {
        Map<String, Object> columns = new LinkedHashMap<>(values);
        try (var metadata = connection.getMetaData().getColumns(connection.getCatalog(), null, table, null)) {
            while (metadata.next()) {
                String name = metadata.getString("COLUMN_NAME");
                if (!columns.containsKey(name) && metadata.getInt("NULLABLE") == 0 && metadata.getString("COLUMN_DEF") == null) {
                    int type = metadata.getInt("DATA_TYPE");
                    columns.put(name, switch (type) {
                        case Types.CHAR, Types.VARCHAR, Types.LONGVARCHAR -> "test";
                        case Types.TIMESTAMP, Types.DATE -> java.sql.Timestamp.valueOf("2026-11-30 12:00:00");
                        default -> 0;
                    });
                }
            }
        }
        String sql = "INSERT INTO dao_test_" + table + " (" + String.join(",", columns.keySet()) + ") VALUES ("
                + String.join(",", java.util.Collections.nCopies(columns.size(), "?")) + ")";
        try (var statement = connection.prepareStatement(sql)) {
            int i = 1;
            for (Object value : columns.values()) statement.setObject(i++, value);
            statement.executeUpdate();
        }
    }

    private void execute(String sql) throws Exception {
        try (var statement = connection.createStatement()) { statement.executeUpdate(temporarySql(sql)); }
        session.clearCache();
    }

    private long number(String sql) throws Exception {
        try (var statement = connection.createStatement(); var result = statement.executeQuery(temporarySql(sql))) {
            assertThat(result.next()).isTrue();
            return result.getLong(1);
        }
    }

    private static String temporarySql(String sql) {
        for (String table : TABLES) sql = sql.replaceAll("\\b" + table + "\\b", "dao_test_" + table);
        return sql;
    }

    /** 仅替换测试SQL中的物理表名；列、条件、JOIN、参数和生产XML原样执行。 */
    @Intercepts(@Signature(type = StatementHandler.class, method = "prepare", args = {Connection.class, Integer.class}))
    static class TemporaryTableInterceptor implements Interceptor {
        @Override
        public Object intercept(Invocation invocation) throws Throwable {
            var bound = ((StatementHandler) invocation.getTarget()).getBoundSql();
            SystemMetaObject.forObject(bound).setValue("sql", temporarySql(bound.getSql()));
            return invocation.proceed();
        }
    }
}
