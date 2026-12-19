package com.zeroone.star.j9.transport.waybill;

import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillFeeMapper;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillMapper;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillVoucherMapper;import com.zeroone.star.j9.transport.waybill.mapper.WaybillRouteMapper;import com.zeroone.star.j9.transport.waybill.service.*;
import com.zeroone.star.j9.transport.waybill.service.impl.WaybillFeeServiceImpl;
import com.zeroone.star.j9.transport.waybill.service.impl.WaybillServiceImpl;
import com.zeroone.star.j9.transport.waybill.service.support.WaybillAccessSupport;
import com.zeroone.star.j9.transport.waybill.service.support.WaybillOperationSupport;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.config.mybatis.MybatisPlusConfig;
import com.zeroone.star.project.dto.j9.waybill.*;
import org.apache.ibatis.executor.statement.StatementHandler;
import org.apache.ibatis.plugin.*;
import org.apache.ibatis.reflection.SystemMetaObject;
import org.apache.ibatis.session.SqlSessionFactory;
import org.junit.jupiter.api.*;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;
import org.mybatis.spring.SqlSessionFactoryBean;
import org.mybatis.spring.SqlSessionTemplate;
import org.springframework.context.annotation.*;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.datasource.DataSourceTransactionManager;
import org.springframework.jdbc.datasource.DriverManagerDataSource;
import org.springframework.transaction.PlatformTransactionManager;
import org.springframework.transaction.annotation.EnableTransactionManagement;
import org.springframework.transaction.support.TransactionSynchronizationManager;
import org.springframework.aop.support.AopUtils;

import javax.sql.DataSource;
import java.math.BigDecimal;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.sql.*;
import java.util.*;
import java.util.concurrent.*;
import java.util.concurrent.atomic.AtomicLong;

import static org.assertj.core.api.Assertions.*;
import static org.junit.jupiter.api.Assumptions.assumeTrue;
import static org.mockito.ArgumentMatchers.*;
import static org.mockito.Mockito.*;

/** 独立前缀表、真实Spring事务及多连接并发；远程能力仅在本测试中模拟。 */
@TestInstance(TestInstance.Lifecycle.PER_CLASS)
class WaybillServiceMySqlTest {
    private static final List<String> TABLES = List.of("t_order", "t_waybill", "t_waybill_cost",
            "t_waybill_receive_cost", "t_pay_order", "t_pay_order_cost", "t_pay_order_receive",
            "t_driver_bank", "t_fleet_bank", "t_oil_card", "t_serial_number", "t_serial_number_record", "t_order_goods", "t_waybill_goods");
    private final String prefix = "wbsvc_test_" + UUID.randomUUID().toString().replace("-", "").substring(0, 10) + "_";
    private final AtomicLong sequence = new AtomicLong(90000);
    private final List<String> created = new ArrayList<>();
    private AnnotationConfigApplicationContext context;
    private JdbcTemplate jdbc;
    private WaybillFeeService fees;
    private WaybillService waybills;
    private WaybillFeeMapper feeMapper;
    private WaybillMapper waybillMapper;
    private WorkflowStub gateway;

    @BeforeAll
    void initialize() throws Exception {
        String file = System.getProperty("waybill.dao.test.config", System.getenv("TMS_DAO_TEST_CONFIG"));
        assumeTrue(file != null && !file.isBlank(), "需要仓库外MySQL properties连接配置");
        Properties properties = new Properties();
        try (var input = Files.newBufferedReader(Path.of(file), StandardCharsets.UTF_8)) { properties.load(input); }
        DriverManagerDataSource datasource = new DriverManagerDataSource(properties.getProperty("url"),
                properties.getProperty("username"), properties.getProperty("password"));
        jdbc = new JdbcTemplate(datasource);
        // 仅创建并清理本次随机命名的表；所有生产SQL经测试拦截器改写到这些表。
        try {
            for (String table : TABLES) {
                String target = prefix + table;
                if (!target.matches("wbsvc_test_[a-f0-9]{10}_t_[a-z_]+")) throw new IllegalStateException("测试表名越界");
                jdbc.execute("CREATE TABLE `" + target + "` LIKE `" + table + "`");
                created.add(target);
            }
            var configuration = WaybillDaoMappingTest.loadConfiguration();
            configuration.addInterceptor(new MybatisPlusConfig().mybatisPlusInterceptor());
            configuration.addInterceptor(new TableInterceptor(prefix));
            SqlSessionFactoryBean factory = new SqlSessionFactoryBean();
            factory.setDataSource(datasource);
            factory.setConfiguration(configuration);
            SqlSessionTemplate template = new SqlSessionTemplate(Objects.requireNonNull(factory.getObject()));
            feeMapper = spy(template.getMapper(WaybillFeeMapper.class));
            waybillMapper = spy(template.getMapper(WaybillMapper.class));
            gateway = mock(WorkflowStub.class);
            UserHolder holder = mock(UserHolder.class);
            when(holder.getCurrentUser()).thenReturn(UserDTO.builder().id("9001").username("service-test")
                    .enterpriseId(1L).userType(1).build());
            context = new AnnotationConfigApplicationContext();
            context.registerBean(DataSource.class, () -> datasource);
            context.registerBean(WaybillFeeMapper.class, () -> feeMapper);
            context.registerBean(WaybillMapper.class, () -> waybillMapper);
            // 登录上下文已由测试提供，不对模拟对象执行生产JWT依赖注入。
            context.getBeanFactory().registerSingleton("userHolder", holder);
            context.registerBean(WorkflowStub.class, () -> gateway);
            context.register(TransactionConfiguration.class);
            context.refresh();
            fees = context.getBean("feeService", WaybillFeeService.class);
            waybills = context.getBean("waybillService", WaybillService.class);
            assertThat(AopUtils.isAopProxy(fees)).isTrue();
            assertThat(AopUtils.isAopProxy(waybills)).isTrue();
        } catch (Exception failure) {
            close();
            throw failure;
        }
    }

    @BeforeEach
    void seed() throws Exception {
        for (String table : TABLES) jdbc.update("DELETE FROM `" + prefix + table + "`");
        reset(feeMapper, waybillMapper, gateway);
        insert("t_order", Map.of("order_id", 201L, "enterprise_id", 1L, "status", 50, "tax_point", 9));
        for (long id : List.of(101L, 102L)) {
            insert("t_waybill", Map.of("waybill_id", id, "waybill_number", "SVC-" + id,
                    "order_id", 201L, "enterprise_id", 1L, "waybill_status", 20, "audit_status", 3,
                    "settle_type", 10, "driver_id", 301L, "fleet_id", 303L, "vehicle_id", 302L));
            update("UPDATE t_waybill SET submit_receive_flag=0,cash_pay_status=0,oil_card_pay_status=0,pay_status=0,"
                    + "paid_amount=0,flow_instance_id=NULL WHERE waybill_id=" + id);
        }
        for (int index = 0; index < 3; index++) {
            insert("t_waybill_cost", Map.of("waybill_cost_id", 401L + index, "waybill_id", 101L,
                    "cost_item_category", List.of(1, 10, 15).get(index), "cost_item_type", 1,
                    "cost_item_name", List.of("现金", "异常费", "油卡").get(index), "paid_cost_amount", 0,
                    "cost_amount", List.of(1000, 100, 300).get(index)));
        }
        for (long id : List.of(501L, 502L)) insert("t_waybill_receive_cost", Map.of(
                "waybill_receive_cost_id", id, "waybill_id", 101L, "cost_item_category", 1,
                "cost_item_type", 50, "cost_amount", 900));
        insert("t_driver_bank", Map.of("bank_id", 801L, "driver_id", 301L, "deleted_flag", 0,
                "bank_name", "bank", "account_name", "driver", "bank_account", "test-account"));
        insert("t_fleet_bank", Map.of("bank_id", 803L, "fleet_id", 303L, "deleted_flag", 0,
                "bank_name", "bank", "account_name", "fleet", "bank_account", "test-account"));
        insert("t_oil_card", Map.of("oil_card_id", 1001L, "enterprise_id", 1L,
                "type", 2, "disabled_flag", 0, "deleted_flag", 0));
        insert("t_serial_number", Map.of("serial_number_id", 7, "business_name", "付款单号",
                "format", "TFK[yyyy][mm][dd][nnnn]", "rule_type", "day", "init_number", 1, "step_random_range", 1));
        update("UPDATE t_serial_number SET last_number=NULL,last_time=NULL WHERE serial_number_id=7");
        insert("t_order_goods", Map.of("order_goods_id", 601L, "order_id", "201", "goods_quantity", 10, "goods_unit", 30));
        for (long id : List.of(101L, 102L)) insert("t_waybill_goods", Map.of("waybill_goods_id", id + 600,
                "waybill_id", id, "order_id", 201L, "order_goods_id", 601L, "goods_quantity", id == 101 ? 4 : 6, "goods_unit", 30));
        when(gateway.startPayOrderApproval(anyLong(), anyString(), anyInt(), anyLong(), anyLong(), nullable(String.class)))
                .thenAnswer(call -> {
                    assertThat(TransactionSynchronizationManager.isActualTransactionActive()).isTrue();
                    return sequence.incrementAndGet();
                });

    }

    @Test
    void cashAndOilHaveSeparateTypesAndFullSnapshotsWithoutPayingAnything() {
        fees.addCashSettlement(cash());
        fees.addOilCardSettlement(oil());
        assertThat(value("SELECT COUNT(1) FROM t_pay_order")).isEqualTo(2);
        assertThat(value("SELECT payable_total_amount FROM t_pay_order WHERE pay_order_type=0")).isEqualTo(1100);
        assertThat(value("SELECT payable_total_amount FROM t_pay_order WHERE pay_order_type=10")).isEqualTo(300);
        assertThat(value("SELECT SUM(cost_amount) FROM t_pay_order_cost")).isEqualTo(1400);
        assertThat(value("SELECT COUNT(1) FROM t_pay_order_receive")).isEqualTo(1);
        assertThat(value("SELECT SUM(paid_total_amount) FROM t_pay_order")).isZero();
        assertThat(value("SELECT COUNT(1) FROM t_pay_order WHERE flow_instance_id>0 AND audit_status=1 AND pay_order_status=10")).isEqualTo(2);
        assertThat(value("SELECT cash_pay_status FROM t_waybill WHERE waybill_id=101")).isEqualTo(10);
        assertThat(value("SELECT oil_card_pay_status FROM t_waybill WHERE waybill_id=101")).isEqualTo(10);
        assertThat(value("SELECT paid_amount FROM t_waybill WHERE waybill_id=101")).isZero();
        verify(gateway).startPayOrderApproval(anyLong(), anyString(), eq(0), eq(1L), eq(9001L), isNull());
        verify(gateway).startPayOrderApproval(anyLong(), anyString(), eq(10), eq(1L), eq(9001L), isNull());
        assertThatThrownBy(() -> fees.addCashSettlement(cash())).isInstanceOf(BusinessException.class);
        assertThatThrownBy(() -> fees.addOilCardSettlement(oil())).isInstanceOf(BusinessException.class);
        assertThat(value("SELECT COUNT(1) FROM t_pay_order")).isEqualTo(2);
    }

    @Test
    void fleetUsesFleetBankAndVoidApplicationCanBeResubmitted() {
        update("UPDATE t_waybill SET settle_type=20 WHERE waybill_id=101");
        assertThatThrownBy(() -> fees.addCashSettlement(cash())).hasMessageContaining("银行卡");
        WaybillCashSettleDTO request = cash();
        request.setBankId(803L);
        fees.addCashSettlement(request);
        assertThat(jdbc.queryForObject(sql("SELECT receive_account_name FROM t_pay_order_receive"), String.class)).isEqualTo("fleet");
        update("UPDATE t_pay_order SET pay_order_status=50");
        update("UPDATE t_waybill SET cash_pay_status=0,pay_status=0 WHERE waybill_id=101");
        fees.addCashSettlement(request);
        assertThat(value("SELECT COUNT(1) FROM t_pay_order WHERE pay_order_status<>50")).isEqualTo(1);
    }

    @ParameterizedTest
    @ValueSource(strings = {"type=1", "enterprise_id=2", "disabled_flag=1", "deleted_flag=1"})
    void invalidOilCardsCannotCreateAnyApplication(String assignment) {
        update("UPDATE t_oil_card SET " + assignment + " WHERE oil_card_id=1001");
        assertThatThrownBy(() -> fees.addOilCardSettlement(oil())).hasMessageContaining("油卡不存在");
        assertNoApplication();
    }

    @ParameterizedTest
    @ValueSource(strings = {"main", "cost", "bank", "approval", "flow", "status"})
    void cashCreationRollsBackEveryLocalWriteWhenAnyStageFails(String stage) {
        switch (stage) {
            case "main" -> doThrow(new IllegalStateException("injected")).when(feeMapper).insertPayOrder(any(), eq(1L));
            case "cost" -> doThrow(new IllegalStateException("injected")).when(feeMapper).insertPayOrderCosts(anyLong(), anyList(), eq(1L));
            case "bank" -> doThrow(new IllegalStateException("injected")).when(feeMapper).insertPayOrderReceive(any(), eq(1L));
            case "approval" -> doThrow(new IllegalStateException("injected")).when(gateway)
                    .startPayOrderApproval(anyLong(), anyString(), anyInt(), anyLong(), anyLong(), nullable(String.class));
            case "flow" -> doThrow(new IllegalStateException("injected")).when(feeMapper).updateFlowInstanceId(anyLong(), eq(1L), anyLong());
            case "status" -> doThrow(new IllegalStateException("injected")).when(waybillMapper).updatePayStatus(any(), eq(1L));
            default -> throw new IllegalArgumentException(stage);
        }
        assertThatThrownBy(() -> fees.addCashSettlement(cash())).hasMessage("injected");
        assertNoApplication();
        if (List.of("flow", "status").contains(stage)) verify(gateway).cancelApproval(anyLong(), eq(1L), eq(9001L));
    }

    @Test
    void feeChangesRollBackBothDetailGroupsWhenSummaryWriteFails() {
        doThrow(new IllegalStateException("summary failure")).when(waybillMapper).updateCostSummary(any(), eq(1L));
        assertThatThrownBy(() -> fees.modifyCost(cost())).hasMessage("summary failure");
        assertThat(value("SELECT cost_amount FROM t_waybill_cost WHERE waybill_cost_id=401")).isEqualTo(1000);
        assertThat(value("SELECT cost_amount FROM t_waybill_receive_cost WHERE waybill_receive_cost_id=501")).isEqualTo(900);
    }

    @Test
    void approvedCompletedWaybillWithHistoricalFlowCanBeCancelledWithoutDeletingCosts() {
        update("UPDATE t_waybill SET waybill_status=30,flow_instance_id=8001 WHERE waybill_id=101");
        waybills.modifyCancelStatus(101L);
        assertThat(value("SELECT waybill_status FROM t_waybill WHERE waybill_id=101")).isEqualTo(50);
        assertThat(value("SELECT COUNT(1) FROM t_waybill_cost")).isEqualTo(3);
        verify(gateway, never()).cancelApproval(anyLong(), anyLong(), anyLong());
        assertThat(value("SELECT schedule_flag FROM t_order WHERE order_id=201")).isZero();
    }

    @Test
    void orderRecalculationFailureRollsBackLocalCancellation() {
        doThrow(new IllegalStateException("recalculate failure")).when(waybillMapper).updateOrderSchedule(201L, 1L, false);
        assertThatThrownBy(() -> waybills.modifyCancelStatus(101L)).hasMessage("recalculate failure");
        assertThat(value("SELECT waybill_status FROM t_waybill WHERE waybill_id=101")).isEqualTo(20);
    }

    @Test
    void productionCancellationWorksLocallyButStillRejectsUnintegratedApproval() {
        WaybillService production = context.getBean("unintegratedWaybillService", WaybillService.class);
        assertThat(AopUtils.isAopProxy(production)).isTrue();
        production.modifyCancelStatus(101L);
        assertThat(value("SELECT waybill_status FROM t_waybill WHERE waybill_id=101")).isEqualTo(50);
        assertThat(value("SELECT schedule_flag FROM t_order WHERE order_id=201")).isZero();
        update("UPDATE t_waybill SET audit_status=1,flow_instance_id=8001 WHERE waybill_id=102");
        assertThatThrownBy(() -> production.modifyCancelStatus(102L))
                .isInstanceOf(BusinessException.class).hasMessageContaining("审批撤销服务尚未接入");
        assertThat(value("SELECT waybill_status FROM t_waybill WHERE waybill_id=102")).isEqualTo(20);
    }

    @Test
    void twoConcurrentCashRequestsCreateOnlyOneApplication() throws Exception {
        List<Boolean> result = concurrent(() -> fees.addCashSettlement(cash()), () -> fees.addCashSettlement(cash()));
        assertThat(result.stream().filter(Boolean::booleanValue).count()).isEqualTo(1);
        assertThat(value("SELECT COUNT(1) FROM t_pay_order")).isEqualTo(1);
    }

    @Test
    void concurrentFeeChangeAndApplicationSnapshotAlwaysAgree() throws Exception {
        concurrent(() -> fees.modifyCost(cost()), () -> fees.addCashSettlement(cash()));
        assertThat(value("SELECT COUNT(1) FROM t_pay_order")).isEqualTo(1);
        assertThat(value("SELECT payable_total_amount FROM t_pay_order"))
                .isEqualTo(value("SELECT SUM(cost_amount) FROM t_waybill_cost WHERE cost_item_category<>15"));
        assertThat(value("SELECT SUM(cost_amount) FROM t_pay_order_cost"))
                .isEqualTo(value("SELECT payable_total_amount FROM t_pay_order"));
    }

    @Test
    void concurrentCancellationAndApplicationCannotBothCommit() throws Exception {
        List<Boolean> result = concurrent(() -> waybills.modifyCancelStatus(101L), () -> fees.addCashSettlement(cash()));
        assertThat(result.stream().filter(Boolean::booleanValue).count()).isEqualTo(1);
        boolean cancelled = value("SELECT waybill_status FROM t_waybill WHERE waybill_id=101") == 50;
        assertThat(value("SELECT COUNT(1) FROM t_pay_order")).isEqualTo(cancelled ? 0 : 1);
    }

    @Test
    void concurrentCancellationOfTwoWaybillsOnSameOrderBothCompletes() throws Exception {
        assertThat(concurrent(() -> waybills.modifyCancelStatus(101L), () -> waybills.modifyCancelStatus(102L)))
                .containsExactly(true, true);
        assertThat(value("SELECT COUNT(1) FROM t_waybill WHERE waybill_status=50")).isEqualTo(2);
    }

    @Test
    void realNumbersFollowPaymentRuleAndEachCategoryGetsItsOwnNumber() {
        fees.addCashSettlement(cash());
        fees.addOilCardSettlement(oil());
        String day = java.time.LocalDate.now().format(java.time.format.DateTimeFormatter.BASIC_ISO_DATE);
        assertThat(jdbc.queryForList(sql("SELECT pay_order_number FROM t_pay_order ORDER BY pay_order_number"), String.class))
                .containsExactly("TFK" + day + "0001", "TFK" + day + "0002");
        assertThat(value("SELECT COUNT(1) FROM t_serial_number_record")).isEqualTo(1);
        assertThat(value("SELECT `count` FROM t_serial_number_record")).isEqualTo(2);
        assertThat(value("SELECT last_number FROM t_serial_number WHERE serial_number_id=7")).isEqualTo(2);
    }

    @RepeatedTest(5)
    void firstConcurrentApplicationsOnDifferentOrdersShareOneLockedSequence() throws Exception {
        insert("t_order", Map.of("order_id", 202L, "enterprise_id", 1L, "status", 50, "tax_point", 9));
        update("UPDATE t_waybill SET order_id=202 WHERE waybill_id=102");
        insert("t_waybill_cost", Map.of("waybill_cost_id", 451L, "waybill_id", 102L, "cost_item_category", 1,
                "cost_item_type", 1, "cost_item_name", "运费", "cost_amount", 100, "paid_cost_amount", 0));
        WaybillCashSettleDTO other = cash(); other.setWaybillId(102L);
        assertThat(concurrent(() -> fees.addCashSettlement(cash()), () -> fees.addCashSettlement(other)))
                .containsExactly(true, true);
        assertThat(value("SELECT COUNT(DISTINCT pay_order_number) FROM t_pay_order")).isEqualTo(2);
        assertThat(value("SELECT COUNT(1) FROM t_serial_number_record")).isEqualTo(1);
        assertThat(value("SELECT last_number FROM t_serial_number WHERE serial_number_id=7")).isEqualTo(2);
    }

    @Test
    void missingRealApprovalRollsBackApplicationAndRealSerialWrites() {
        WaybillFeeService production = context.getBean("unintegratedFeeService", WaybillFeeService.class);
        assertThatThrownBy(() -> production.addCashSettlement(cash()))
                .isInstanceOf(BusinessException.class).hasMessageContaining("结算审批服务尚未接入");
        assertNoApplication();
        assertThat(value("SELECT COUNT(1) FROM t_serial_number_record")).isZero();
        assertThat(value("SELECT COUNT(1) FROM t_serial_number WHERE last_number IS NOT NULL")).isZero();
    }

    @ParameterizedTest
    @ValueSource(strings = {"missing", "init", "step", "format", "cycle", "duplicateRecord", "overflow", "collision"})
    void invalidNumberRulesAndHistoryCannotCreateAnApplication(String invalid) throws Exception {
        switch (invalid) {
            case "missing" -> update("DELETE FROM t_serial_number");
            case "init" -> update("UPDATE t_serial_number SET init_number=0");
            case "step" -> update("UPDATE t_serial_number SET step_random_range=0");
            case "format" -> update("UPDATE t_serial_number SET format='TFK[yyyy][mm][dd][unknown]'");
            case "cycle" -> update("UPDATE t_serial_number SET format='TFK[nnnn]'");
            case "overflow" -> update("UPDATE t_serial_number SET last_number=9223372036854775807,last_time=NOW()");
            case "collision" -> {
                insert("t_pay_order", Map.of("pay_order_id", 999L, "waybill_id", 102L, "pay_order_status", 50,
                        "pay_order_number", "TFK" + java.time.LocalDate.now().format(java.time.format.DateTimeFormatter.BASIC_ISO_DATE) + "0001"));
            }
            case "duplicateRecord" -> {
                for (int i = 0; i < 2; i++) insert("t_serial_number_record", Map.of("serial_number_id", 7,
                        "record_date", java.sql.Date.valueOf(java.time.LocalDate.now()), "last_number", 1,
                        "last_time", java.sql.Timestamp.valueOf(java.time.LocalDateTime.now())));
            }
            default -> throw new IllegalArgumentException(invalid);
        }
        assertThatThrownBy(() -> fees.addCashSettlement(cash())).isInstanceOf(BusinessException.class);
        assertThat(value("SELECT COUNT(1) FROM t_pay_order WHERE waybill_id=101")).isZero();
        assertThat(value("SELECT cash_pay_status FROM t_waybill WHERE waybill_id=101")).isZero();
        verify(gateway, never()).startPayOrderApproval(anyLong(), anyString(), anyInt(), anyLong(), anyLong(), nullable(String.class));
    }

    @ParameterizedTest
    @ValueSource(strings = {"day", "month", "year", "none"})
    void serialPeriodResetAndContinuousRulesUseTheCorrectPreviousValue(String period) {
        update("UPDATE t_serial_number SET rule_type='" + period + "',last_number=90,last_time=DATE_SUB(NOW(),INTERVAL 1 YEAR)");
        fees.addCashSettlement(cash());
        assertThat(value("SELECT last_number FROM t_serial_number WHERE serial_number_id=7"))
                .isEqualTo(period.equals("none") ? 91 : 1);
    }

    @ParameterizedTest
    @ValueSource(strings = {"day", "month", "year", "none"})
    void samePeriodContinuesFromLastNumberEvenWithoutTodaysRecord(String period) {
        update("UPDATE t_serial_number SET rule_type='" + period + "',last_number=90,last_time=NOW()");
        fees.addCashSettlement(cash());
        assertThat(value("SELECT last_number FROM t_serial_number WHERE serial_number_id=7")).isEqualTo(91);
        assertThat(value("SELECT last_number FROM t_serial_number_record")).isEqualTo(91);
    }

    @Test
    void randomStepPreservesInitialNumberAndStaysWithinConfiguredRange() {
        update("UPDATE t_serial_number SET init_number=100,step_random_range=10");
        fees.addCashSettlement(cash());
        assertThat(value("SELECT last_number FROM t_serial_number WHERE serial_number_id=7")).isEqualTo(100);
        fees.addOilCardSettlement(oil());
        assertThat(value("SELECT last_number FROM t_serial_number WHERE serial_number_id=7")).isBetween(101L, 110L);
    }

    @Test
    void cancellationKeepsOtherValidAllocationsAndCompletesFullyAssignedOrder() {
        update("UPDATE t_waybill_goods SET goods_quantity=10 WHERE waybill_id=102");
        waybills.modifyCancelStatus(101L);
        assertThat(value("SELECT schedule_flag FROM t_order WHERE order_id=201")).isEqualTo(1);
        assertThat(value("SELECT status FROM t_order WHERE order_id=201")).isEqualTo(60);
        assertThat(value("SELECT goods_quantity FROM t_waybill_goods WHERE waybill_id=102")).isEqualTo(10);
    }

    @Test
    void remainingQuantityClearsAssignmentWithoutRewritingCompletedOrderStatus() {
        update("UPDATE t_order SET status=60,schedule_flag=1 WHERE order_id=201");
        waybills.modifyCancelStatus(101L);
        assertThat(value("SELECT schedule_flag FROM t_order WHERE order_id=201")).isZero();
        assertThat(value("SELECT status FROM t_order WHERE order_id=201")).isEqualTo(60);
        assertThat(value("SELECT COUNT(1) FROM t_waybill_goods")).isEqualTo(2);
    }

    @Test
    void foreignEnterpriseAllocationDoesNotAffectOrderRecalculation() throws Exception {
        insert("t_waybill", Map.of("waybill_id", 103L, "order_id", 201L, "enterprise_id", 2L, "waybill_status", 20));
        insert("t_waybill_goods", Map.of("waybill_goods_id", 703L, "waybill_id", 103L, "order_id", 201L,
                "order_goods_id", 601L, "goods_quantity", 999, "goods_unit", 30));
        waybills.modifyCancelStatus(101L);
        assertThat(value("SELECT schedule_flag FROM t_order WHERE order_id=201")).isZero();
        assertThat(value("SELECT waybill_status FROM t_waybill WHERE waybill_id=103")).isEqualTo(20);
    }

    @ParameterizedTest
    @ValueSource(strings = {"missingGoods", "invalidUnit", "negativeQuantity", "foreignGoods"})
    void invalidOrderAllocationRollsBackCancellation(String invalid) {
        switch (invalid) {
            case "missingGoods" -> update("DELETE FROM t_order_goods");
            case "invalidUnit" -> update("UPDATE t_waybill_goods SET goods_unit=40 WHERE waybill_id=102");
            case "negativeQuantity" -> update("UPDATE t_waybill_goods SET goods_quantity=-1 WHERE waybill_id=102");
            case "foreignGoods" -> update("UPDATE t_waybill_goods SET order_goods_id=999 WHERE waybill_id=102");
            default -> throw new IllegalArgumentException(invalid);
        }
        assertThatThrownBy(() -> waybills.modifyCancelStatus(101L)).isInstanceOf(BusinessException.class);
        assertThat(value("SELECT waybill_status FROM t_waybill WHERE waybill_id=101")).isEqualTo(20);
    }

    @Test
    void repeatedUnchangedCostSubmissionSkipsAllUpdatesButCanRepairWrongSummary() {
        fees.modifyCost(cost());
        clearInvocations(feeMapper, waybillMapper);
        fees.modifyCost(cost());
        verify(feeMapper, never()).updatePayableCosts(anyLong(), anyLong(), anyList());
        verify(feeMapper, never()).updateReceiveCosts(anyLong(), anyLong(), anyList());
        verify(waybillMapper, never()).updateCostSummary(any(), anyLong());
        update("UPDATE t_waybill SET profit_amount=NULL,receive_amount=1 WHERE waybill_id=101");
        fees.modifyCost(cost());
        verify(waybillMapper).updateCostSummary(any(), eq(1L));
        assertThat(value("SELECT receive_amount FROM t_waybill WHERE waybill_id=101")).isEqualTo(1805);
        verify(feeMapper, never()).updatePayableCosts(anyLong(), anyLong(), anyList());
    }

    @Test
    void remarkOnlyChangeWritesDetailWithoutUpdatingSummary() {
        fees.modifyCost(cost());
        clearInvocations(feeMapper, waybillMapper);
        WaybillCostDTO request = cost();
        request.getCostItemList().get(0).setRemark("备注变化");
        request.getCostItemList().get(0).setCostAmount(new BigDecimal("1100.0000"));
        request.getReceiveCostItemList().get(0).setCostAmount(new BigDecimal("905.0000"));
        fees.modifyCost(request);
        verify(feeMapper).updatePayableCosts(eq(101L), eq(1L), anyList());
        verify(feeMapper, never()).updateReceiveCosts(anyLong(), anyLong(), anyList());
        verify(waybillMapper, never()).updateCostSummary(any(), anyLong());
        assertThat(jdbc.queryForObject(sql("SELECT remark FROM t_waybill_cost WHERE waybill_cost_id=401"), String.class))
                .isEqualTo("备注变化");
    }

    @Test
    void equalAmountsWithDifferentScaleDoNotWriteAnyTable() {
        fees.modifyCost(cost());
        clearInvocations(feeMapper, waybillMapper);
        WaybillCostDTO request = cost();
        request.getCostItemList().get(0).setCostAmount(new BigDecimal("1100.0000"));
        request.getReceiveCostItemList().get(0).setCostAmount(new BigDecimal("905.0000"));
        fees.modifyCost(request);
        verify(feeMapper, never()).updatePayableCosts(anyLong(), anyLong(), anyList());
        verify(feeMapper, never()).updateReceiveCosts(anyLong(), anyLong(), anyList());
        verify(waybillMapper, never()).updateCostSummary(any(), anyLong());
    }

    @ParameterizedTest
    @ValueSource(strings = {"success", "shortWrite", "secondBatchFailure"})
    void multipleSnapshotBatchesAreCompleteOrRollBackTogether(String scenario) {
        for (int index = 0; index < 199; index++) {
            update("INSERT INTO t_waybill_cost (waybill_cost_id,waybill_id,cost_item_id,cost_item_type,"
                    + "cost_item_category,cost_item_name,cost_amount,paid_cost_amount) SELECT " + (10000 + index)
                    + ",waybill_id,cost_item_id,cost_item_type,cost_item_category,cost_item_name,1,0 "
                    + "FROM t_waybill_cost WHERE waybill_cost_id=401");
        }
        var batches = new java.util.concurrent.atomic.AtomicInteger();
        doAnswer(call -> {
            int batch = batches.incrementAndGet();
            if (scenario.equals("secondBatchFailure") && batch == 2) throw new IllegalStateException("second batch failed");
            int count = (Integer) call.callRealMethod();
            return scenario.equals("shortWrite") ? count - 1 : count;
        }).when(feeMapper).insertPayOrderCosts(anyLong(), anyList(), eq(1L));
        if (scenario.equals("success")) {
            fees.addCashSettlement(cash());
            assertThat(batches.get()).isEqualTo(2);
            assertThat(value("SELECT COUNT(1) FROM t_pay_order_cost")).isEqualTo(201);
            assertThat(value("SELECT SUM(cost_amount) FROM t_pay_order_cost")).isEqualTo(1299);
            assertThat(value("SELECT payable_total_amount FROM t_pay_order")).isEqualTo(1299);
        } else {
            assertThatThrownBy(() -> fees.addCashSettlement(cash())).isInstanceOf(RuntimeException.class);
            assertNoApplication();
            assertThat(value("SELECT COUNT(1) FROM t_serial_number_record")).isZero();
            verify(gateway, never()).startPayOrderApproval(anyLong(), anyString(), anyInt(), anyLong(), anyLong(), nullable(String.class));
        }
    }

    private List<Boolean> concurrent(Runnable first, Runnable second) throws Exception {
        ExecutorService executor = Executors.newFixedThreadPool(2);
        CyclicBarrier barrier = new CyclicBarrier(2);
        try {
            List<Future<Boolean>> futures = new ArrayList<>();
            for (Runnable task : List.of(first, second)) futures.add(executor.submit(() -> {
                barrier.await(5, TimeUnit.SECONDS);
                try { task.run(); return true; }
                catch (BusinessException expected) { return false; }
            }));
            return List.of(futures.get(0).get(15, TimeUnit.SECONDS), futures.get(1).get(15, TimeUnit.SECONDS));
        } finally { executor.shutdownNow(); }
    }

    private void assertNoApplication() {
        for (String table : List.of("t_pay_order", "t_pay_order_cost", "t_pay_order_receive"))
            assertThat(value("SELECT COUNT(1) FROM " + table)).as(table).isZero();
        assertThat(value("SELECT cash_pay_status FROM t_waybill WHERE waybill_id=101")).isZero();
        assertThat(value("SELECT oil_card_pay_status FROM t_waybill WHERE waybill_id=101")).isZero();
    }

    private static WaybillCashSettleDTO cash() {
        WaybillCashSettleDTO request = new WaybillCashSettleDTO();
        request.setWaybillId(101L); request.setBankId(801L); return request;
    }

    private static WaybillOilCardSettleDTO oil() {
        WaybillOilCardSettleDTO request = new WaybillOilCardSettleDTO();
        request.setWaybillId(101L); request.setOilCardId(1001L); return request;
    }

    private static WaybillCostDTO cost() {
        WaybillCostItemDTO payable = new WaybillCostItemDTO();
        payable.setWaybillCostId(401L); payable.setCostAmount(new BigDecimal("1100"));
        WaybillReceiveCostItemDTO receive = new WaybillReceiveCostItemDTO();
        receive.setWaybillReceiveCostId(501L); receive.setCostAmount(new BigDecimal("905"));
        WaybillCostDTO request = new WaybillCostDTO();
        request.setWaybillId(101L); request.setCostItemList(List.of(payable)); request.setReceiveCostItemList(List.of(receive));
        return request;
    }

    private String sql(String source) { return replaceTables(source, prefix); }
    private void update(String source) { jdbc.update(sql(source)); }
    private long value(String source) { return Objects.requireNonNull(jdbc.queryForObject(sql(source), Long.class)); }

    private void insert(String table, Map<String, Object> values) throws Exception {
        Map<String, Object> columns = new LinkedHashMap<>(values);
        try (Connection connection = Objects.requireNonNull(jdbc.getDataSource()).getConnection();
             var metadata = connection.getMetaData().getColumns(connection.getCatalog(), null, table, null)) {
            while (metadata.next()) {
                String name = metadata.getString("COLUMN_NAME");
                if (!columns.containsKey(name) && metadata.getInt("NULLABLE") == 0 && metadata.getString("COLUMN_DEF") == null) {
                    columns.put(name, switch (metadata.getInt("DATA_TYPE")) {
                        case Types.CHAR, Types.VARCHAR, Types.LONGVARCHAR -> "test";
                        case Types.TIMESTAMP, Types.DATE -> Timestamp.valueOf("2026-12-01 12:00:00");
                        default -> 0;
                    });
                }
            }
        }
        jdbc.update("INSERT INTO `" + prefix + table + "` (" + String.join(",", columns.keySet()) + ") VALUES ("
                + String.join(",", Collections.nCopies(columns.size(), "?")) + ")", columns.values().toArray());
    }

    @AfterAll
    void close() {
        if (context != null) context.close();
        if (jdbc != null) for (String table : created) {
            if (!table.startsWith(prefix) || !TABLES.contains(table.substring(prefix.length())))
                throw new IllegalStateException("拒绝清理非测试表");
            jdbc.execute("DROP TABLE `" + table + "`");
        }
        created.clear();
    }

    private static String replaceTables(String sql, String prefix) {
        for (String table : TABLES) sql = sql.replaceAll("\\b" + table + "\\b", prefix + table);
        return sql;
    }

    @Intercepts(@Signature(type = StatementHandler.class, method = "prepare", args = {Connection.class, Integer.class}))
    static class TableInterceptor implements Interceptor {
        private final String prefix;
        TableInterceptor(String prefix) { this.prefix = prefix; }
        @Override public Object intercept(Invocation invocation) throws Throwable {
            var bound = ((StatementHandler) invocation.getTarget()).getBoundSql();
            SystemMetaObject.forObject(bound).setValue("sql", replaceTables(bound.getSql(), prefix));
            return invocation.proceed();
        }
    }

    /** 仅测试使用，生产Service不依赖此接口。 */
    interface WorkflowStub {
        Long startPayOrderApproval(Long id, String number, Integer type, Long enterprise, Long user, String remark);
        void cancelApproval(Long flow, Long enterprise, Long user);
    }

    @Configuration
    @EnableTransactionManagement
    static class TransactionConfiguration {
        @Bean PlatformTransactionManager transactionManager(DataSource source) { return new DataSourceTransactionManager(source); }
        @Bean WaybillOperationSupport support(UserHolder holder, WaybillMapper mapper) { return new WaybillOperationSupport(holder, mapper); }
        @Bean WaybillFeeService feeService(WaybillFeeMapper feeMapper, WaybillMapper mapper, WaybillOperationSupport support,
                                           UserHolder holder, WorkflowStub gateway) {
            return new WaybillFeeServiceImpl(feeMapper, mapper, new WaybillAccessSupport(mapper, holder), support) {
                @Override protected Long startPayOrderApproval(Long id, String number, Integer type, Long enterprise, Long user, String remark) {
                    return gateway.startPayOrderApproval(id, number, type, enterprise, user, remark);
                }
                @Override protected void cancelApproval(Long flow, Long enterprise, Long user) { gateway.cancelApproval(flow, enterprise, user); }
            };
        }
        @Bean WaybillService waybillService(WaybillFeeMapper feeMapper, WaybillMapper mapper, WaybillOperationSupport support,
                                           WaybillRouteMapper pathMapper, WaybillVoucherMapper voucherMapper, UserHolder holder,
                                           WorkflowStub gateway) {
            return new WaybillServiceImpl(mapper, pathMapper, new WaybillAccessSupport(mapper, holder), holder, org.mockito.Mockito.mock(com.zeroone.star.project.components.excel.ExcelComponent.class), voucherMapper, org.mockito.Mockito.mock(com.zeroone.star.j9.transport.contract.mapper.ContractMapper.class), support, feeMapper) {
                @Override protected void cancelApproval(Long flow, Long enterprise, Long user) { gateway.cancelApproval(flow, enterprise, user); }
            };
        }
        @Bean WaybillFeeService unintegratedFeeService(WaybillFeeMapper feeMapper, WaybillMapper mapper,
                                                      WaybillOperationSupport support, UserHolder holder) {
            return new WaybillFeeServiceImpl(feeMapper, mapper, new WaybillAccessSupport(mapper, holder), support);
        }
        @Bean WaybillService unintegratedWaybillService(WaybillFeeMapper feeMapper, WaybillMapper mapper,
                                                       WaybillOperationSupport support, WaybillRouteMapper pathMapper,
                                                       WaybillVoucherMapper voucherMapper, UserHolder holder) {
            return new WaybillServiceImpl(mapper, pathMapper, new WaybillAccessSupport(mapper, holder), holder, org.mockito.Mockito.mock(com.zeroone.star.project.components.excel.ExcelComponent.class), voucherMapper, org.mockito.Mockito.mock(com.zeroone.star.j9.transport.contract.mapper.ContractMapper.class), support, feeMapper);
        }
    }
}
