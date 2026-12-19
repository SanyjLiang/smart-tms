package com.zeroone.star.bizoffice;

import cn.hutool.json.JSONUtil;
import com.zeroone.star.bizoffice.service.enterprise.baseinfo.IEnterpriseBaseInfoService;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.baseinfo.EnterpriseUpdateDTO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.beseinfo.EnterpriseVO;
import jakarta.annotation.Resource;
import org.junit.jupiter.api.Test;
import org.springframework.transaction.annotation.Transactional;

import java.util.Map;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertTrue;

/**
 * <p>
 * 描述：企业基础信息服务测试（查询、修改）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
class EnterpriseBaseInfoTest extends AbstractBizofficeTest {

    @Resource
    IEnterpriseBaseInfoService enterpriseBaseInfoService;

    @Test
    @Transactional
    void testQueryEnterprise() {
        insertEnterprise(ENTERPRISE_ID, "杭州物流有限公司");

        EnterpriseVO vo = enterpriseBaseInfoService.queryEnterprise(ENTERPRISE_ID);
        System.out.println(JSONUtil.toJsonPrettyStr(vo));
        assertNotNull(vo);
        assertEquals("杭州物流有限公司", vo.getEnterpriseName());

        assertNull(enterpriseBaseInfoService.queryEnterprise(BASE_ID + 999), "不存在的企业应返回 null");
    }

    @Test
    @Transactional
    void testUpdateEnterprise() {
        insertEnterprise(ENTERPRISE_ID, "改前企业名");

        EnterpriseUpdateDTO dto = new EnterpriseUpdateDTO();
        dto.setEnterpriseId(ENTERPRISE_ID);
        dto.setEnterpriseName("改后企业名");
        dto.setEnterpriseShortName("改后简称");
        dto.setContact("李四");
        dto.setContactPhone("13900000000");
        dto.setEmail("test@example.com");
        dto.setAddress("杭州市西湖区");
        assertTrue(enterpriseBaseInfoService.updateEnterprise(dto));

        Map<String, Object> row = jdbc.queryForMap("""
                SELECT enterprise_name, enterprise_short_name, contact, email FROM t_oa_enterprise WHERE enterprise_id = ?
                """, ENTERPRISE_ID);
        System.out.println("修改后的企业信息 = " + row);
        assertEquals("改后企业名", row.get("enterprise_name"));
        assertEquals("改后简称", row.get("enterprise_short_name"));
        assertEquals("test@example.com", row.get("email"));
    }
}
