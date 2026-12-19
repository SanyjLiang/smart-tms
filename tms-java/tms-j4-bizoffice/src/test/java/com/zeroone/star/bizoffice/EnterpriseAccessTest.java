package com.zeroone.star.bizoffice;

import com.zeroone.star.bizoffice.service.enterprise.EnterpriseAccessService;
import jakarta.annotation.Resource;
import org.junit.jupiter.api.Test;
import org.springframework.http.HttpStatus;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.server.ResponseStatusException;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

/**
 * <p>
 * 描述：企业业务访问校验测试
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
@Transactional
class EnterpriseAccessTest extends AbstractBizofficeTest {

    @Resource
    EnterpriseAccessService enterpriseAccessService;

    @Test
    void testGetCurrentEnterpriseId() {
        insertEmployee(BASE_ID + 10, "emp_ok");
        loginAs("emp_ok");

        Long enterpriseId = enterpriseAccessService.getCurrentEnterpriseId();
        System.out.println("当前企业ID = " + enterpriseId);
        assertEquals(ENTERPRISE_ID, enterpriseId);
    }

    @Test
    void testGetCurrentEnterpriseIdWithoutLogin() {
        anonymous();

        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> enterpriseAccessService.getCurrentEnterpriseId());
        System.out.println("未登录异常 = " + ex.getStatusCode() + " " + ex.getReason());
        assertEquals(HttpStatus.UNAUTHORIZED, ex.getStatusCode());
    }

    @Test
    void testGetCurrentEnterpriseIdWithUnknownUser() {
        loginAs("emp_not_exist");

        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> enterpriseAccessService.getCurrentEnterpriseId());
        System.out.println("无员工记录异常 = " + ex.getStatusCode() + " " + ex.getReason());
        assertEquals(HttpStatus.FORBIDDEN, ex.getStatusCode());
    }

    @Test
    void testGetCurrentEnterpriseIdWithAmbiguousUser() {
        insertEmployee(BASE_ID + 11, ENTERPRISE_ID, "emp_dup");
        insertEmployee(BASE_ID + 12, ENTERPRISE_ID + 100, "emp_dup");
        loginAs("emp_dup");

        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> enterpriseAccessService.getCurrentEnterpriseId());
        System.out.println("同名员工异常 = " + ex.getStatusCode() + " " + ex.getReason());
        assertEquals(HttpStatus.FORBIDDEN, ex.getStatusCode());
    }

    @Test
    void testCheckEnterprise() {
        insertEmployee(BASE_ID + 13, "emp_chk");
        loginAs("emp_chk");

        assertEquals(ENTERPRISE_ID, enterpriseAccessService.checkEnterprise(ENTERPRISE_ID));

        ResponseStatusException cross = assertThrows(ResponseStatusException.class,
                () -> enterpriseAccessService.checkEnterprise(ENTERPRISE_ID + 100));
        System.out.println("跨企业异常 = " + cross.getStatusCode() + " " + cross.getReason());
        assertEquals(HttpStatus.FORBIDDEN, cross.getStatusCode());

        ResponseStatusException illegal = assertThrows(ResponseStatusException.class,
                () -> enterpriseAccessService.checkEnterprise(0L));
        System.out.println("非法企业ID异常 = " + illegal.getStatusCode() + " " + illegal.getReason());
        assertEquals(HttpStatus.BAD_REQUEST, illegal.getStatusCode());
    }
}
