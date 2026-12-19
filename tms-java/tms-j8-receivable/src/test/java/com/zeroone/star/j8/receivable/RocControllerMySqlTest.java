package com.zeroone.star.j8.receivable;

import com.baomidou.mybatisplus.core.MybatisConfiguration;
import com.baomidou.mybatisplus.extension.plugins.MybatisPlusInterceptor;
import com.baomidou.mybatisplus.extension.spring.MybatisSqlSessionFactoryBean;
import com.nimbusds.jose.JWSAlgorithm;
import com.nimbusds.jose.JWSHeader;
import com.nimbusds.jose.crypto.RSASSASigner;
import com.nimbusds.jose.jwk.RSAKey;
import com.nimbusds.jose.jwk.gen.RSAKeyGenerator;
import com.nimbusds.jwt.JWTClaimsSet;
import com.nimbusds.jwt.SignedJWT;
import com.zeroone.star.j8.receivable.config.MyBatisInit;
import com.zeroone.star.j8.receivable.controller.RocController;
import com.zeroone.star.j8.receivable.service.RocAccess;
import com.zeroone.star.j8.receivable.service.RocConverterImpl;
import com.zeroone.star.j8.receivable.service.impl.RocServiceImpl;
import com.zeroone.star.project.components.jwt.JwtComponent;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.exception.GlobalExceptionHandler;
import com.zeroone.star.project.vo.JsonVO;
import org.apache.ibatis.session.SqlSessionFactory;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.condition.EnabledIfSystemProperty;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Configuration;
import org.springframework.context.annotation.Import;
import org.springframework.core.io.ByteArrayResource;
import org.springframework.core.io.ClassPathResource;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.datasource.DataSourceTransactionManager;
import org.springframework.jdbc.datasource.DriverManagerDataSource;
import org.springframework.test.context.junit.jupiter.SpringJUnitConfig;
import org.springframework.test.util.ReflectionTestUtils;
import org.springframework.test.web.servlet.MockMvc;
import org.springframework.test.web.servlet.ResultActions;
import org.springframework.test.web.servlet.setup.MockMvcBuilders;
import org.springframework.transaction.annotation.EnableTransactionManagement;

import javax.sql.DataSource;
import java.time.Instant;
import java.util.Base64;
import java.util.Date;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.Executors;
import java.util.concurrent.TimeUnit;

import static org.assertj.core.api.Assertions.assertThat;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.delete;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.put;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;

@SpringJUnitConfig(RocControllerMySqlTest.Config.class)
@EnabledIfSystemProperty(named = "roc.test.jdbc-url", matches = "jdbc:mysql:.+")
class RocControllerMySqlTest {
    private static final String PATH = "/receive-order";
    private static final String CONFIRM = """
            {"receiveOrderId":91001,"confirmTime":"2026-11-27","attachment":"voucher.pdf"}
            """;
    private static final String VOID = """
            {"receiveOrderId":91001,"deleteRemark":"  金额有误  "}
            """;

    @Autowired
    private DataSource dataSource;
    @Autowired
    private RocController controller;
    @Autowired
    private JwtComponent jwtComponent;

    private JdbcTemplate jdbc;
    private MockMvc mvc;
    private RSAKey key;
    private String financeToken;

    @BeforeEach
    void setUp() throws Exception {
        key = new RSAKeyGenerator(2048).generate();
        String publicPem = "-----BEGIN PUBLIC KEY-----\n"
                + Base64.getMimeEncoder().encodeToString(key.toRSAPublicKey().getEncoded())
                + "\n-----END PUBLIC KEY-----\n";
        ReflectionTestUtils.setField(jwtComponent, "publicPem", new ByteArrayResource(publicPem.getBytes()));
        mvc = MockMvcBuilders.standaloneSetup(controller)
                .setControllerAdvice(new GlobalExceptionHandler(JsonVO::create)).build();
        financeToken = token("caiwu", 99901);
        jdbc = new JdbcTemplate(dataSource);
        jdbc.update("""
                INSERT INTO t_shipper(shipper_id, enterprise_id, consignor, short_name, manager_id,
                                      customer_service_id, audit_status, create_user_id, create_user_name)
                VALUES (91001, 1, '测试物流有限公司', '测试物流', 14, 12, 1, 11, '蔡武')
                """);
        jdbc.update("""
                INSERT INTO t_receive_order(receive_order_id, receive_order_number, shipper_id, enterprise_id,
                                            total_amount, business_date, create_time, create_user_name, check_remark)
                VALUES (91001, 'ROC-001', 91001, 1, 100, '2026-11-30 20:00:00', '2026-11-27 23:59:59', '蔡武', '原备注'),
                       (91002, 'ROC-002', 91001, 1, 100, '2026-11-01 00:00:00', '2026-11-27 23:59:59', '蔡武', NULL),
                       (91003, 'ROC-003', 91001, 2, 100, '2026-11-01 00:00:00', '2026-11-27 23:59:59', '他人', NULL)
                """);
        jdbc.update("""
                INSERT INTO t_waybill(waybill_id, waybill_number, order_id, shipper_id, enterprise_id,
                                      settle_type, driver_id, vehicle_id, submit_receive_flag, load_time,
                                      create_user_id, create_user_name)
                VALUES (91001, 'WB-001', 91001, 91001, 1, 10, 1, 1, 1, NOW(), 11, '蔡武')
                """);
        jdbc.update("""
                INSERT INTO t_receive_order_waybill(receive_waybill_id, receive_order_id, waybill_id, receive_amount)
                VALUES (91001, 91001, 91001, 100)
                """);
        jdbc.update("""
                INSERT INTO t_receive_order_invoice(receive_order_invoice_id, receive_order_id, invoice_type,
                                                    invoice_kind_type, invoice_amount, invoice_name)
                VALUES (91001, 91001, 1, 1, 30, '发票抬头'), (91002, 91001, 1, 1, 70, '最新发票抬头')
                """);
        jdbc.update("""
                INSERT INTO t_receive_order_mail_address(id, receive_order_id, receive_person, email)
                VALUES (91001, 91001, '收件人', 'receipt@example.com')
                """);
    }

    @AfterEach
    void removeFixtures() {
        jdbc.update("DELETE FROM t_receive_order_verification WHERE receive_order_id = 91001");
        jdbc.update("DELETE FROM t_receive_order_mail_address WHERE id = 91001");
        jdbc.update("DELETE FROM t_receive_order_invoice WHERE receive_order_invoice_id IN (91001, 91002)");
        jdbc.update("DELETE FROM t_receive_order_waybill WHERE receive_waybill_id IN (91001, 91002)");
        jdbc.update("DELETE FROM t_waybill WHERE waybill_id = 91001");
        jdbc.update("DELETE FROM t_receive_order WHERE receive_order_id BETWEEN 91001 AND 91003");
        jdbc.update("DELETE FROM t_shipper WHERE shipper_id = 91001");
    }

    @Test
    void filtersAndPaginatesWithoutDuplicatingOrders() throws Exception {
        mvc.perform(get(PATH + "/query-page").header("Authorization", financeToken)
                        .param("pageIndex", "1").param("pageSize", "1")
                        .param("keyword", "ROC-").param("shipper", "测试物流").param("sales", "枭首")
                        .param("customerService", "科夫").param("businessMonth", "2026-11")
                        .param("createTimeStart", "2026-11-27").param("createTimeEnd", "2026-11-27"))
                .andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.data.total").value(2))
                .andExpect(jsonPath("$.data.rows[0].receiveOrderNumber").value("ROC-002"));
        mvc.perform(get(PATH + "/query-page").header("Authorization", financeToken)
                        .param("pageIndex", "3").param("pageSize", "1"))
                .andExpect(jsonPath("$.data.total").value(2))
                .andExpect(jsonPath("$.data.rows").isEmpty());
        mvc.perform(get(PATH + "/query-page").header("Authorization", financeToken)
                        .param("pageIndex", "0").param("pageSize", "1"))
                .andExpect(jsonPath("$.code").value(9995));
    }

    @Test
    void readsRelatedRecordsAndRejectsAnotherEnterprise() throws Exception {
        insertPartialVerification();
        detail(91001).andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.data.payAmount").value(20))
                .andExpect(jsonPath("$.data.remainAmount").value(80))
                .andExpect(jsonPath("$.data.consignee").value("收件人"))
                .andExpect(jsonPath("$.data.waybillCharges[0].waybillNumber").value("WB-001"))
                .andExpect(jsonPath("$.data.invoices.length()").value(2))
                .andExpect(jsonPath("$.data.verificationRecords[0].sequenceCode").value("PARTIAL"));
        detail(91003).andExpect(jsonPath("$.code").value(9999));
        detail(0).andExpect(jsonPath("$.code").value(9995));
    }

    @Test
    void confirmsAndRecordsTheActualOperator() throws Exception {
        mvc.perform(put(PATH + "/confirm").header("Authorization", financeToken)
                        .contentType("application/json").content(CONFIRM.replace("2026-11-27", "2026-11-31")))
                .andExpect(jsonPath("$.code").value(9995));
        confirm().andExpect(jsonPath("$.code").value(10000));
        detail(91001).andExpect(jsonPath("$.data.checkStatus").value(2))
                .andExpect(jsonPath("$.data.checkUserName").value("蔡武"))
                .andExpect(jsonPath("$.data.checkTime").value("2026-11-27 00:00:00"))
                .andExpect(jsonPath("$.data.checkAttachment").value("voucher.pdf"));
        assertThat(number("SELECT check_user_id FROM t_receive_order WHERE receive_order_id=91001")).isEqualTo(11);
        assertThat(number("SELECT update_version FROM t_receive_order WHERE receive_order_id=91001")).isEqualTo(1);
        confirm().andExpect(jsonPath("$.code").value(9999));
        voidOrder().andExpect(jsonPath("$.code").value(9999));
    }

    @Test
    void voidsPendingOrderAndKeepsTheMainAuditRecord() throws Exception {
        voidOrder().andExpect(jsonPath("$.code").value(10000));
        detail(91001).andExpect(jsonPath("$.data.deletedFlag").value(1))
                .andExpect(jsonPath("$.data.deleteRemark").value("金额有误"))
                .andExpect(jsonPath("$.data.checkRemark").value("原备注"))
                .andExpect(jsonPath("$.data.waybillCharges").isEmpty())
                .andExpect(jsonPath("$.data.mailAddresses").isEmpty())
                .andExpect(jsonPath("$.data.invoices").isEmpty());
        assertThat(number("SELECT submit_receive_flag FROM t_waybill WHERE waybill_id=91001")).isZero();
        mvc.perform(get(PATH + "/query-page").header("Authorization", financeToken)
                        .param("pageIndex", "1").param("pageSize", "10").param("deletedFlag", "1"))
                .andExpect(jsonPath("$.data.rows[0].receiveOrderId").value(91001));
        voidOrder().andExpect(jsonPath("$.code").value(9999));
    }

    @Test
    void doesNotReleaseAWaybillThatHasAnotherActiveOrder() throws Exception {
        jdbc.update("""
                INSERT INTO t_receive_order_waybill(receive_waybill_id, receive_order_id, waybill_id, receive_amount)
                VALUES (91002, 91002, 91001, 100)
                """);
        voidOrder().andExpect(jsonPath("$.code").value(10000));
        assertThat(number("SELECT submit_receive_flag FROM t_waybill WHERE waybill_id=91001")).isEqualTo(1);
    }

    @Test
    void rejectsVoidingAnIssuedInvoiceOrPartialPayment() throws Exception {
        jdbc.update("UPDATE t_receive_order_invoice SET invoice_status=0 WHERE receive_order_invoice_id=91001");
        voidOrder().andExpect(jsonPath("$.code").value(9999));
        jdbc.update("UPDATE t_receive_order_invoice SET invoice_status=1 WHERE receive_order_invoice_id=91001");
        jdbc.update("UPDATE t_receive_order_invoice SET invoice_number='INV-001' WHERE receive_order_invoice_id=91001");
        voidOrder().andExpect(jsonPath("$.code").value(9999));
        jdbc.update("UPDATE t_receive_order_invoice SET invoice_number=NULL WHERE receive_order_invoice_id=91001");
        insertPartialVerification();
        voidOrder().andExpect(jsonPath("$.code").value(9999));
        assertThat(number("SELECT deleted_flag FROM t_receive_order WHERE receive_order_id=91001")).isZero();
        assertThat(number("SELECT submit_receive_flag FROM t_waybill WHERE waybill_id=91001")).isEqualTo(1);
    }

    @Test
    void rollsBackTheVoidIfReturningTheWaybillFails() throws Exception {
        jdbc.execute("""
                ALTER TABLE t_waybill ADD CONSTRAINT roc_test_keep_submitted
                CHECK (waybill_id != 91001 OR submit_receive_flag != 0)
                """);
        try {
            voidOrder().andExpect(jsonPath("$.code").value(9994));
            assertThat(number("SELECT deleted_flag FROM t_receive_order WHERE receive_order_id=91001")).isZero();
            assertThat(number("SELECT update_version FROM t_receive_order WHERE receive_order_id=91001")).isZero();
            assertThat(number("SELECT COUNT(*) FROM t_receive_order_invoice WHERE receive_order_id=91001")).isEqualTo(2);
        } finally {
            jdbc.execute("ALTER TABLE t_waybill DROP CHECK roc_test_keep_submitted");
        }
    }

    @Test
    void confirmationAndVoidCannotBothSucceed() throws Exception {
        var executor = Executors.newFixedThreadPool(2);
        var ready = new CountDownLatch(1);
        try {
            var confirm = executor.submit(() -> {
                ready.await();
                return bodyCode(confirm());
            });
            var voidOrder = executor.submit(() -> {
                ready.await();
                return bodyCode(voidOrder());
            });
            ready.countDown();
            assertThat(java.util.List.of(confirm.get(10, TimeUnit.SECONDS), voidOrder.get(10, TimeUnit.SECONDS)))
                    .containsExactlyInAnyOrder(10000, 9999);
            assertThat(number("SELECT update_version FROM t_receive_order WHERE receive_order_id=91001")).isEqualTo(1);
        } finally {
            executor.shutdownNow();
        }
    }

    @Test
    void requiresAVerifiedTokenAndTheSpecificActionPermission() throws Exception {
        mvc.perform(get(PATH + "/detail").param("receiveOrderId", "91001").header("user", "ignored"))
                .andExpect(jsonPath("$.code").value(401));
        String dispatchToken = token("diaodu", 13);
        mvc.perform(get(PATH + "/detail").param("receiveOrderId", "91001").header("Authorization", dispatchToken))
                .andExpect(jsonPath("$.code").value(10000));
        mvc.perform(put(PATH + "/confirm").header("Authorization", dispatchToken)
                        .contentType("application/json").content(CONFIRM))
                .andExpect(jsonPath("$.code").value(403));
    }

    private void insertPartialVerification() {
        jdbc.update("""
                INSERT INTO t_receive_order_verification(record_id, receive_order_id, enterprise_id, bank_name,
                    account_name, account_number, verification_amount, sequence_code, create_user_id, create_user_name)
                VALUES (91001, 91001, 1, '测试银行', '测试账户', '0001', 20, 'PARTIAL', 11, '蔡武')
                """);
    }

    private ResultActions detail(long id) throws Exception {
        return mvc.perform(get(PATH + "/detail").header("Authorization", financeToken)
                .param("receiveOrderId", Long.toString(id)));
    }

    private ResultActions confirm() throws Exception {
        return mvc.perform(put(PATH + "/confirm").header("Authorization", financeToken)
                .contentType("application/json").content(CONFIRM));
    }

    private ResultActions voidOrder() throws Exception {
        return mvc.perform(delete(PATH + "/void").header("Authorization", financeToken)
                .contentType("application/json").content(VOID));
    }

    private int number(String query) {
        return jdbc.queryForObject(query, Integer.class);
    }

    private static int bodyCode(ResultActions result) throws Exception {
        return com.jayway.jsonpath.JsonPath.read(result.andReturn().getResponse().getContentAsString(), "$.code");
    }

    private String token(String loginName, long userId) throws Exception {
        var jwt = new SignedJWT(new JWSHeader(JWSAlgorithm.RS256), new JWTClaimsSet.Builder()
                .subject(loginName).claim("id", userId)
                .expirationTime(Date.from(Instant.now().plusSeconds(600))).build());
        jwt.sign(new RSASSASigner(key));
        return "Bearer " + jwt.serialize();
    }

    @Configuration(proxyBeanMethods = false)
    @EnableTransactionManagement
    @Import({MyBatisInit.class, RocController.class, RocServiceImpl.class, RocConverterImpl.class, RocAccess.class,
            JwtComponent.class, UserHolder.class})
    static class Config {
        @Bean
        DataSource dataSource() {
            return new DriverManagerDataSource(System.getProperty("roc.test.jdbc-url"),
                    System.getProperty("roc.test.jdbc-user"), System.getProperty("roc.test.jdbc-password"));
        }

        @Bean
        SqlSessionFactory sqlSessionFactory(DataSource dataSource, MybatisPlusInterceptor interceptor) throws Exception {
            var factory = new MybatisSqlSessionFactoryBean();
            factory.setDataSource(dataSource);
            factory.setConfiguration(new MybatisConfiguration());
            factory.setMapperLocations(new ClassPathResource("mapper/ReceiveOrderMapper.xml"));
            factory.setPlugins(interceptor);
            return factory.getObject();
        }

        @Bean
        DataSourceTransactionManager transactionManager(DataSource dataSource) {
            return new DataSourceTransactionManager(dataSource);
        }
    }
}
