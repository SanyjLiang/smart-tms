package com.zeroone.star.bizoffice;

import jakarta.annotation.Resource;
import org.junit.jupiter.api.AfterEach;
import org.springframework.boot.test.context.SpringBootTest;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.mock.web.MockHttpServletRequest;
import org.springframework.web.context.request.RequestContextHolder;
import org.springframework.web.context.request.ServletRequestAttributes;
import org.yaml.snakeyaml.util.UriEncoder;

/**
 * <p>
 * 描述：业务办公服务测试基类，统一提供数据源覆盖、登录态伪造与基础造数
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
@SpringBootTest(properties = {
        AbstractBizofficeTest.MYSQL_URL,
        "spring.cloud.nacos.discovery.enabled=false",
        "spring.cloud.service-registry.auto-registration.enabled=false"
})
public abstract class AbstractBizofficeTest {
    /**
     * 测试库地址：Nacos 里配置的 test 库没有业务表，改用本地已建好全部表结构的 zo_tms
     */
    static final String MYSQL_URL = "spring.datasource.url=jdbc:mysql://127.0.0.1:3306/zo_tms"
            + "?useUnicode=true&useSSL=false&characterEncoding=utf-8&serverTimezone=Asia/Shanghai&allowPublicKeyRetrieval=true";

    /**
     * 测试数据统一使用 90000 以上主键区间，避免与业务数据冲突
     */
    protected static final long BASE_ID = 90000L;

    /**
     * 测试统一使用的企业ID
     */
    protected static final long ENTERPRISE_ID = BASE_ID + 1;

    @Resource
    protected JdbcTemplate jdbc;

    @AfterEach
    void clearRequestContext() {
        RequestContextHolder.resetRequestAttributes();
    }

    /**
     * 伪造网关透传的用户信息，让 UserHolder 能取到当前登录人
     *
     * @param loginName 登录名，对应 t_employee.login_name
     */
    protected void loginAs(String loginName) {
        MockHttpServletRequest request = new MockHttpServletRequest();
        request.addHeader("user", UriEncoder.encode(
                "{\"id\":\"" + BASE_ID + "\",\"sub\":\"" + loginName + "\",\"roles\":[\"ROLE_ADMIN\"]}"));
        RequestContextHolder.setRequestAttributes(new ServletRequestAttributes(request));
    }

    /**
     * 模拟「有请求但未登录」：请求上下文存在，但不带 user 头
     */
    protected void anonymous() {
        RequestContextHolder.setRequestAttributes(
                new ServletRequestAttributes(new MockHttpServletRequest()));
    }

    /**
     * 造一条在职员工
     *
     * @param employeeId 员工ID
     * @param loginName  登录名
     */
    protected void insertEmployee(long employeeId, String loginName) {
        insertEmployee(employeeId, ENTERPRISE_ID, loginName);
    }

    /**
     * 造一条指定企业的在职员工
     *
     * @param employeeId   员工ID
     * @param enterpriseId 企业ID
     * @param loginName    登录名
     */
    protected void insertEmployee(long employeeId, long enterpriseId, String loginName) {
        jdbc.update("""
                INSERT INTO t_employee (employee_id, login_name, login_pwd, actual_name, department_id, enterprise_id)
                VALUES (?, ?, ?, ?, ?, ?)
                """, employeeId, loginName, "123456", loginName, BASE_ID + 2, enterpriseId);
    }

    /**
     * 造一条企业
     *
     * @param enterpriseId 企业ID
     * @param name         企业名称
     */
    protected void insertEnterprise(long enterpriseId, String name) {
        jdbc.update("""
                INSERT INTO t_oa_enterprise (enterprise_id, enterprise_name, unified_social_credit_code,
                                             contact, contact_phone, create_user_id, create_user_name)
                VALUES (?, ?, ?, ?, ?, ?, ?)
                """, enterpriseId, name, "91330100" + enterpriseId, "联系人", "13800000000", BASE_ID, "测试用户");
    }
}
