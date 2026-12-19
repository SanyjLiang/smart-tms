package com.zeroone.star.sysmanager;

import com.baomidou.mybatisplus.core.MybatisConfiguration;
import com.baomidou.mybatisplus.core.config.GlobalConfig;
import com.baomidou.mybatisplus.core.handlers.MetaObjectHandler;
import com.baomidou.mybatisplus.extension.plugins.MybatisPlusInterceptor;
import com.baomidou.mybatisplus.extension.spring.MybatisSqlSessionFactoryBean;
import com.fasterxml.jackson.databind.JsonNode;
import com.fasterxml.jackson.databind.ObjectMapper;
import com.fasterxml.jackson.databind.node.ObjectNode;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j2.sm.mm.MenuAddDTO;
import com.zeroone.star.project.dto.j2.sm.mm.MenuModifyDTO;
import com.zeroone.star.sysmanager.config.MyBatisInit;
import com.zeroone.star.sysmanager.controller.MenuController;
import com.zeroone.star.sysmanager.exception.MenuBusinessException;
import com.zeroone.star.sysmanager.exception.MenuExceptionHandler;
import com.zeroone.star.sysmanager.mapper.MenuMapper;
import com.zeroone.star.sysmanager.service.IMenuService;
import com.zeroone.star.sysmanager.service.impl.MenuServiceImpl;
import io.swagger.v3.core.converter.ModelConverters;
import org.apache.ibatis.session.SqlSessionFactory;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Configuration;
import org.springframework.context.annotation.Import;
import org.springframework.core.io.ClassPathResource;
import org.springframework.http.MediaType;
import org.springframework.http.converter.json.MappingJackson2HttpMessageConverter;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.datasource.DataSourceTransactionManager;
import org.springframework.jdbc.datasource.DriverManagerDataSource;
import org.springframework.jdbc.datasource.init.ResourceDatabasePopulator;
import org.springframework.test.context.bean.override.mockito.MockitoBean;
import org.springframework.test.context.junit.jupiter.SpringJUnitConfig;
import org.springframework.test.web.servlet.MockMvc;
import org.springframework.test.web.servlet.RequestBuilder;
import org.springframework.test.web.servlet.setup.MockMvcBuilders;
import org.springframework.transaction.PlatformTransactionManager;
import org.springframework.transaction.annotation.EnableTransactionManagement;
import org.springframework.validation.beanvalidation.LocalValidatorFactoryBean;

import javax.sql.DataSource;
import java.util.List;
import java.util.concurrent.Callable;
import java.util.concurrent.CyclicBarrier;
import java.util.concurrent.Executors;
import java.util.concurrent.TimeUnit;

import static org.junit.jupiter.api.Assertions.*;
import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.*;

/** 真 Controller、Service、Mapper 与事务；仅登录上下文替换为测试用户。 */
@SpringJUnitConfig(MenuWriteIntegrationTest.Config.class)
class MenuWriteIntegrationTest {
    @Configuration
    @EnableTransactionManagement
    @Import({MyBatisInit.class, MenuServiceImpl.class})
    static class Config {
        @Bean
        DataSource dataSource() {
            String mysqlUrl = System.getenv("MENU_TEST_JDBC_URL");
            if (mysqlUrl != null) {
                // 显式选择 MySQL 时只允许专用临时库，禁止误连项目业务库。
                if (!mysqlUrl.matches("jdbc:mysql://127\\.0\\.0\\.1:3306/zo_tms_menu_test_[a-z0-9]+(?:\\?.*)?")) {
                    throw new IllegalArgumentException("MySQL自测只允许本机 zo_tms_menu_test_ 前缀的独立库");
                }
                return new DriverManagerDataSource(mysqlUrl,
                        System.getenv("MENU_TEST_DB_USER"), System.getenv("MENU_TEST_DB_PASSWORD"));
            }
            return new DriverManagerDataSource(
                    "jdbc:h2:mem:menu-write;MODE=MySQL;DB_CLOSE_DELAY=-1;LOCK_TIMEOUT=10000", "sa", "");
        }

        @Bean
        PlatformTransactionManager transactionManager(DataSource source) {
            return new DataSourceTransactionManager(source);
        }

        @Bean
        SqlSessionFactory sqlSessionFactory(DataSource source, MetaObjectHandler fill,
                                           MybatisPlusInterceptor interceptor) throws Exception {
            MybatisSqlSessionFactoryBean factory = new MybatisSqlSessionFactoryBean();
            factory.setDataSource(source);
            MybatisConfiguration configuration = new MybatisConfiguration();
            configuration.setMapUnderscoreToCamelCase(true);
            configuration.setLogImpl(org.apache.ibatis.logging.nologging.NoLoggingImpl.class);
            factory.setConfiguration(configuration);
            GlobalConfig global = new GlobalConfig();
            global.setMetaObjectHandler(fill);
            global.setBanner(false);
            factory.setGlobalConfig(global);
            factory.setPlugins(interceptor);
            return factory.getObject();
        }

        @Bean
        LocalValidatorFactoryBean validator() {
            return new LocalValidatorFactoryBean();
        }
    }

    @Autowired DataSource source;
    @Autowired IMenuService service;
    @Autowired MenuMapper mapper;
    @Autowired LocalValidatorFactoryBean validator;
    @MockitoBean UserHolder userHolder;

    private final ObjectMapper json = new ObjectMapper();
    private JdbcTemplate db;
    private MockMvc mvc;

    @BeforeEach
    void prepare() {
        db = new JdbcTemplate(source);
        db.execute("DROP TABLE IF EXISTS t_role_menu");
        db.execute("DROP TABLE IF EXISTS t_employee_menu");
        db.execute("DROP TABLE IF EXISTS t_menu");
        new ResourceDatabasePopulator(new ClassPathResource("menu-schema.sql")).execute(source);
        when(userHolder.getCurrentUser()).thenReturn(UserDTO.builder().id("2001").username("menu-test").build());
        mvc = MockMvcBuilders.standaloneSetup(new MenuController(service))
                .setControllerAdvice(new MenuExceptionHandler())
                .setValidator(validator)
                .setMessageConverters(new MappingJackson2HttpMessageConverter(json)).build();
    }

    private ObjectNode validAdd() {
        return json.createObjectNode().put("menuName", "  Menu  ").put("menuType", 2)
                .put("parentId", 0).put("platformFlag", 1).put("sort", 0)
                .put("frameFlag", 0).put("cacheFlag", 0).put("visibleFlag", 0).put("disabledFlag", 0);
    }

    private JsonNode call(RequestBuilder request) throws Exception {
        return json.readTree(mvc.perform(request).andReturn().getResponse().getContentAsString());
    }

    private JsonNode add(ObjectNode request) throws Exception {
        return call(post("/add-menu").contentType(MediaType.APPLICATION_JSON).content(json.writeValueAsBytes(request)));
    }

    private JsonNode patchMenu(ObjectNode request) throws Exception {
        return call(patch("/modify-menu").contentType(MediaType.APPLICATION_JSON).content(json.writeValueAsBytes(request)));
    }

    private ObjectNode patchFor(long id) {
        return json.createObjectNode().put("menuId", id);
    }

    private void seed(long id, int type, int platform, long parent, String name) {
        db.update("INSERT INTO t_menu (menu_id, menu_name, menu_type, platform_flag, parent_id, "
                        + "sort, create_user_id) VALUES (?, ?, ?, ?, ?, 1, 1001)",
                id, name, type, platform, parent);
    }

    private int count(String table, long id) {
        assertTrue(List.of("t_menu", "t_role_menu", "t_employee_menu").contains(table));
        return db.queryForObject("SELECT COUNT(1) FROM " + table + " WHERE menu_id = ?", Integer.class, id);
    }

    private void links(long menu, long suffix) {
        db.update("INSERT INTO t_role_menu(role_menu_id, role_id, menu_id) VALUES (?, 10, ?)", suffix, menu);
        db.update("INSERT INTO t_employee_menu(employee_menu_id, employee_id, menu_id) VALUES (?, 20, ?)", suffix, menu);
    }

    @Test
    void documentsPatchFieldsWithoutExposingInternalPresenceTracking() {
        var schema = ModelConverters.getInstance().read(MenuModifyDTO.class).get("MenuModifyDTO");
        assertNotNull(schema);
        assertEquals(List.of("menuId"), schema.getRequired());
        assertEquals(16, schema.getProperties().size());
        assertFalse(schema.getProperties().containsKey("suppliedFields"));
    }

    @Test
    void doesNotKeepTheObsoletePutMapping() throws Exception {
        seed(1, 2, 1, 0, "Original");
        assertEquals(405, mvc.perform(put("/modify-menu").contentType(MediaType.APPLICATION_JSON)
                .content("{\"menuId\":1,\"menuName\":\"New\"}")).andReturn().getResponse().getStatus());
        assertEquals("Original", mapper.selectById(1L).getMenuName());
    }

    @Test
    void addsDuplicateNamesAndUsesServerAuditAndExplicitZeros() throws Exception {
        long first = add(validAdd()).path("data").asLong();
        assertTrue(first > 0);
        assertEquals(10000, add(validAdd()).path("code").asInt());
        var saved = mapper.selectById(first);
        assertEquals("Menu", saved.getMenuName());
        assertEquals(2001L, saved.getCreateUserId());
        assertNotNull(saved.getCreateTime());
        assertNotNull(saved.getUpdateTime());
        assertEquals(0, saved.getCacheFlag());
        assertEquals(0, saved.getVisibleFlag());
        assertEquals(0, saved.getSort());
        assertEquals(2, db.queryForObject("SELECT COUNT(1) FROM t_menu", Integer.class));
    }

    @ParameterizedTest
    @ValueSource(strings = {"menuName", "menuType", "parentId", "platformFlag", "sort", "frameFlag", "cacheFlag", "visibleFlag", "disabledFlag"})
    void rejectsMissingAndNullRequiredCreateFields(String field) throws Exception {
        ObjectNode missing = validAdd();
        missing.remove(field);
        assertEquals(9995, add(missing).path("code").asInt());
        assertEquals(9995, add(validAdd().putNull(field)).path("code").asInt());
        assertEquals(0, db.queryForObject("SELECT COUNT(1) FROM t_menu", Integer.class));
    }

    @Test
    void checksTrimmedNameLimitsColumnLimitsAndUtf8TextCapacity() throws Exception {
        assertEquals(10000, add(validAdd().put("menuName", " " + "a".repeat(50) + " ")).path("code").asInt());
        for (ObjectNode bad : List.of(validAdd().put("menuName", "  "), validAdd().put("menuName", "a".repeat(51)),
                validAdd().put("path", "a".repeat(256)), validAdd().put("component", "a".repeat(256)),
                validAdd().put("icon", "a".repeat(101)), validAdd().put("perms", "中".repeat(22000)))) {
            assertEquals(9995, add(bad).path("code").asInt());
        }
    }

    @Test
    void rejectsInvalidRangesAndLossyNumberCoercions() throws Exception {
        for (ObjectNode bad : List.of(validAdd().put("menuType", 0), validAdd().put("menuType", 5),
                validAdd().put("parentId", -1), validAdd().put("platformFlag", 2),
                validAdd().put("cacheFlag", -1), validAdd().put("visibleFlag", 1.5),
                validAdd().put("parentId", "9223372036854775808"))) {
            assertEquals(9995, add(bad).path("code").asInt());
        }
    }

    @Test
    void checksParentExistenceTypeDeletionAndPlatform() throws Exception {
        seed(1, 3, 1, 0, "Button");
        seed(2, 4, 1, 0, "Link");
        seed(3, 1, 0, 0, "Tenant root");
        seed(4, 1, 1, 0, "Deleted parent");
        db.update("UPDATE t_menu SET deleted_flag=1 WHERE menu_id=4");
        for (long parent : List.of(1L, 2L, 3L, 4L, 999L)) {
            assertEquals(9999, add(validAdd().put("parentId", parent)).path("code").asInt());
        }
        seed(5, 1, 1, 0, "Platform root");
        assertEquals(10000, add(validAdd().put("parentId", 5)).path("code").asInt());
    }

    @Test
    void patchChangesOnlySuppliedFieldsAndPreservesCreationAudit() throws Exception {
        seed(1, 2, 1, 0, "Original");
        db.update("UPDATE t_menu SET component='keep', context_menu_id=777, icon='keep-icon' WHERE menu_id=1");
        var before = mapper.selectById(1L);
        assertEquals(10000, patchMenu(patchFor(1).put("menuName", "  Renamed  ")).path("code").asInt());
        var after = mapper.selectById(1L);
        assertEquals("Renamed", after.getMenuName());
        assertEquals("keep", after.getComponent());
        assertEquals(777L, after.getContextMenuId());
        assertEquals("keep-icon", after.getIcon());
        assertEquals(before.getCreateUserId(), after.getCreateUserId());
        assertEquals(before.getCreateTime(), after.getCreateTime());
        assertEquals(2001L, after.getUpdateUserId());
    }

    @Test
    void patchDistinguishesOmissionNullEmptyStringAndZero() throws Exception {
        seed(1, 2, 1, 0, "Original");
        db.update("UPDATE t_menu SET component='old', path='old', context_menu_id=777 WHERE menu_id=1");
        var patch = patchFor(1).putNull("component").putNull("contextMenuId").put("path", "").put("cacheFlag", 0);
        assertEquals(10000, patchMenu(patch).path("code").asInt());
        var saved = mapper.selectById(1L);
        assertNull(saved.getComponent());
        assertNull(saved.getContextMenuId());
        assertEquals("", saved.getPath());
        assertEquals(0, saved.getCacheFlag());
        assertEquals("Original", saved.getMenuName());
    }

    @ParameterizedTest
    @ValueSource(strings = {"menuName", "menuType", "parentId", "platformFlag", "sort", "frameFlag", "cacheFlag", "visibleFlag", "disabledFlag"})
    void patchCannotClearRequiredState(String field) throws Exception {
        seed(1, 2, 1, 0, "Original");
        assertEquals(9995, patchMenu(patchFor(1).putNull(field)).path("code").asInt());
        assertEquals("Original", mapper.selectById(1L).getMenuName());
    }

    @Test
    void patchRejectsUnknownProtectedEmptyAndInvalidRequests() throws Exception {
        seed(1, 2, 1, 0, "Original");
        for (ObjectNode bad : List.of(patchFor(1), patchFor(1).put("createUserId", 999),
                patchFor(1).put("deletedFlag", 1), patchFor(1).put("suppliedFieldTypo", "path"),
                patchFor(1).put("menuType", 1.5), patchFor(1).put("menuName", " "),
                json.createObjectNode().put("menuName", "No ID"))) {
            assertEquals(9995, patchMenu(bad).path("code").asInt());
        }
        assertEquals(1001L, mapper.selectById(1L).getCreateUserId());
    }

    @Test
    void preventsSelfAndDescendantParentChanges() throws Exception {
        seed(1, 1, 1, 0, "Root");
        seed(2, 2, 1, 1, "Child");
        assertEquals(9999, patchMenu(patchFor(1).put("parentId", 1)).path("code").asInt());
        assertEquals(9999, patchMenu(patchFor(1).put("parentId", 2)).path("code").asInt());
        assertEquals(0L, mapper.selectById(1L).getParentId());
    }

    @Test
    void preventsMakingParentALeafOrSplittingPlatforms() throws Exception {
        seed(1, 1, 1, 0, "Root");
        seed(2, 2, 1, 1, "Child");
        assertEquals(9999, patchMenu(patchFor(1).put("menuType", 3)).path("code").asInt());
        assertEquals(9999, patchMenu(patchFor(1).put("menuType", 4)).path("code").asInt());
        assertEquals(9999, patchMenu(patchFor(1).put("platformFlag", 0)).path("code").asInt());
        assertEquals(9999, patchMenu(patchFor(2).put("platformFlag", 0)).path("code").asInt());
    }

    @Test
    void rejectsMissingDeletedAndInvalidTargets() throws Exception {
        seed(1, 2, 1, 0, "Deleted");
        db.update("UPDATE t_menu SET deleted_flag=1 WHERE menu_id=1");
        assertNull(mapper.selectById(1L));
        for (long id : List.of(1L, 999L)) {
            assertEquals(9999, patchMenu(patchFor(id).put("icon", "new")).path("code").asInt());
            assertEquals(9999, call(delete("/remove-menu/{id}", id)).path("code").asInt());
        }
        assertEquals(9995, call(delete("/remove-menu/0")).path("code").asInt());
        assertEquals(9995, call(delete("/remove-menu/not-a-number")).path("code").asInt());
    }

    @Test
    void childPreventsDeleteWithoutChangingAuthorizationLinks() throws Exception {
        seed(1, 1, 1, 0, "Root");
        seed(2, 2, 1, 1, "Child");
        links(1, 101);
        assertEquals(9999, call(delete("/remove-menu/1")).path("code").asInt());
        assertNotNull(mapper.selectById(1L));
        assertEquals(1, count("t_role_menu", 1));
        assertEquals(1, count("t_employee_menu", 1));
    }

    @Test
    void logicalDeleteCleansOnlyTargetAuthorizationsAndIgnoresDeletedChildren() throws Exception {
        seed(1, 2, 1, 0, "Delete target");
        seed(2, 2, 1, 0, "Keep target");
        seed(3, 3, 1, 1, "Old child");
        db.update("UPDATE t_menu SET deleted_flag=1 WHERE menu_id=3");
        links(1, 101);
        links(2, 102);
        assertEquals(10000, call(delete("/remove-menu/1")).path("code").asInt());
        assertNull(mapper.selectById(1L));
        assertEquals(1, count("t_menu", 1));
        assertEquals(1, db.queryForObject("SELECT deleted_flag FROM t_menu WHERE menu_id=1", Integer.class));
        assertEquals(2001L, db.queryForObject("SELECT update_user_id FROM t_menu WHERE menu_id=1", Long.class));
        assertEquals(0, count("t_role_menu", 1));
        assertEquals(0, count("t_employee_menu", 1));
        assertEquals(1, count("t_role_menu", 2));
        assertEquals(1, count("t_employee_menu", 2));
    }

    @Test
    void failedMenuDeleteRollsBackBothPreviouslyDeletedLinkSets() throws Exception {
        seed(1, 2, 1, 0, "force-delete-failure");
        links(1, 101);
        assertEquals(9999, call(delete("/remove-menu/1")).path("code").asInt());
        assertNotNull(mapper.selectById(1L));
        assertEquals(1, count("t_role_menu", 1));
        assertEquals(1, count("t_employee_menu", 1));
    }

    @Test
    void doesNotInventContextMenuDeleteOrCleanupRules() throws Exception {
        seed(1, 2, 1, 0, "Target");
        seed(2, 3, 1, 0, "Unrelated button");
        db.update("UPDATE t_menu SET context_menu_id=1 WHERE menu_id=2");
        assertEquals(10000, call(delete("/remove-menu/1")).path("code").asInt());
        assertEquals(1L, mapper.selectById(2L).getContextMenuId());
    }

    @Test
    void missingOrInvalidCurrentUserCannotWrite() throws Exception {
        seed(1, 2, 1, 0, "Original");
        when(userHolder.getCurrentUser()).thenReturn(null);
        assertEquals(401, add(validAdd()).path("code").asInt());
        assertEquals(401, patchMenu(patchFor(1).put("menuName", "New")).path("code").asInt());
        assertEquals(401, call(delete("/remove-menu/1")).path("code").asInt());
        when(userHolder.getCurrentUser()).thenReturn(UserDTO.builder().id("not-numeric").build());
        assertEquals(401, add(validAdd()).path("code").asInt());
        assertEquals("Original", mapper.selectById(1L).getMenuName());
    }

    private boolean attempt(Callable<Long> operation, CyclicBarrier barrier) throws Exception {
        barrier.await(5, TimeUnit.SECONDS);
        try {
            operation.call();
            return true;
        } catch (MenuBusinessException e) {
            return false;
        }
    }

    @Test
    void concurrentMovesCannotCreateCycle() throws Exception {
        seed(1, 1, 1, 0, "One");
        seed(2, 1, 1, 0, "Two");
        var barrier = new CyclicBarrier(2);
        var executor = Executors.newFixedThreadPool(2);
        try {
            var first = executor.submit(() -> attempt(() -> service.modifyMenu(
                    json.treeToValue(patchFor(1).put("parentId", 2), MenuModifyDTO.class)), barrier));
            var second = executor.submit(() -> attempt(() -> service.modifyMenu(
                    json.treeToValue(patchFor(2).put("parentId", 1), MenuModifyDTO.class)), barrier));
            assertNotEquals(first.get(15, TimeUnit.SECONDS), second.get(15, TimeUnit.SECONDS));
            assertFalse(mapper.selectById(1L).getParentId() == 2L && mapper.selectById(2L).getParentId() == 1L);
        } finally {
            executor.shutdownNow();
        }
    }

    @Test
    void concurrentChildInsertAndParentDeleteCannotLeaveOrphan() throws Exception {
        seed(1, 1, 1, 0, "Root");
        var barrier = new CyclicBarrier(2);
        var executor = Executors.newFixedThreadPool(2);
        try {
            var add = executor.submit(() -> attempt(() -> service.addMenu(
                    json.treeToValue(validAdd().put("parentId", 1), MenuAddDTO.class)), barrier));
            var delete = executor.submit(() -> attempt(() -> service.removeMenu(1L), barrier));
            assertNotEquals(add.get(15, TimeUnit.SECONDS), delete.get(15, TimeUnit.SECONDS));
            int children = db.queryForObject("SELECT COUNT(1) FROM t_menu WHERE parent_id=1 AND deleted_flag=0", Integer.class);
            assertFalse(children > 0 && mapper.selectById(1L) == null);
        } finally {
            executor.shutdownNow();
        }
    }
}
