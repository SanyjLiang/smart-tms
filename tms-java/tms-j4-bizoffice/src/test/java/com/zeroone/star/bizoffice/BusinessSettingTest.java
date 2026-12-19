package com.zeroone.star.bizoffice;

import com.zeroone.star.bizoffice.service.enterprise.businesssetting.IBusinessSettingService;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.businesssetting.BusinessSettingUpdateDTO;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.businesssetting.BusinessSettingQuery;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.businesssetting.BusinessSettingVO;
import jakarta.annotation.Resource;
import org.junit.jupiter.api.Test;
import org.springframework.http.HttpStatus;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.server.ResponseStatusException;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

/**
 * <p>
 * 描述：企业业务设置服务测试（查询、保存、参数校验）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
class BusinessSettingTest extends AbstractBizofficeTest {

    @Resource
    IBusinessSettingService businessSettingService;

    @Test
    @Transactional
    void testQueryAndSaveBusinessSetting() {
        insertEnterprise(ENTERPRISE_ID, "杭州物流有限公司");
        insertEmployee(BASE_ID + 80, "setting_user");
        loginAs("setting_user");

        BusinessSettingQuery query = new BusinessSettingQuery();
        query.setEnterpriseId(ENTERPRISE_ID);
        query.setSettingKey("contract_message_receiver");
        assertNull(businessSettingService.getBusinessSetting(query), "未配置时应返回 null");

        BusinessSettingUpdateDTO dto = new BusinessSettingUpdateDTO();
        dto.setEnterpriseId(ENTERPRISE_ID);
        dto.setSettingKey("contract_message_receiver");
        dto.setSettingValue("");
        assertTrue(businessSettingService.saveBusinessSetting(dto));

        BusinessSettingVO inserted = businessSettingService.getBusinessSetting(query);
        System.out.println("新增后的业务设置 = " + inserted);
        assertNotNull(inserted);
        assertEquals("", inserted.getSettingValue(), "空字符串是合法配置值");
        assertEquals("contract_message_receiver", inserted.getSettingName(), "未传名称时以 key 兜底");

        dto.setSettingValue("张三");
        dto.setSettingName("合同消息接收人");
        assertTrue(businessSettingService.saveBusinessSetting(dto));

        BusinessSettingVO updated = businessSettingService.getBusinessSetting(query);
        System.out.println("修改后的业务设置 = " + updated);
        assertEquals("张三", updated.getSettingValue());
        assertEquals("合同消息接收人", updated.getSettingName());
    }

    @Test
    void testQueryValidation() {
        BusinessSettingQuery emptyKey = new BusinessSettingQuery();
        emptyKey.setEnterpriseId(ENTERPRISE_ID);
        emptyKey.setSettingKey(" ");
        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> businessSettingService.getBusinessSetting(emptyKey));
        System.out.println("key 为空异常 = " + ex.getStatusCode() + " " + ex.getReason());
        assertEquals(HttpStatus.BAD_REQUEST, ex.getStatusCode());
    }

    @Test
    void testSaveValidation() {
        BusinessSettingUpdateDTO nullValue = new BusinessSettingUpdateDTO();
        nullValue.setEnterpriseId(ENTERPRISE_ID);
        nullValue.setSettingKey("contract_message_receiver");
        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> businessSettingService.saveBusinessSetting(nullValue));
        System.out.println("value 为 null 异常 = " + ex.getStatusCode() + " " + ex.getReason());
        assertEquals(HttpStatus.BAD_REQUEST, ex.getStatusCode());
    }

    @Test
    @Transactional
    void testCrossEnterpriseForbidden() {
        insertEnterprise(ENTERPRISE_ID + 100, "其他企业");
        insertEmployee(BASE_ID + 81, "setting_user2");
        loginAs("setting_user2");

        BusinessSettingQuery query = new BusinessSettingQuery();
        query.setEnterpriseId(ENTERPRISE_ID + 100);
        query.setSettingKey("contract_message_receiver");
        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> businessSettingService.getBusinessSetting(query));
        System.out.println("跨企业访问异常 = " + ex.getStatusCode());
        assertEquals(HttpStatus.FORBIDDEN, ex.getStatusCode());
    }
}
