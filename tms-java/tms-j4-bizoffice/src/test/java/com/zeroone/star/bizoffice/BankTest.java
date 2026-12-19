package com.zeroone.star.bizoffice;

import cn.hutool.json.JSONUtil;
import com.zeroone.star.bizoffice.service.enterprise.bank.IBankService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.bank.BankAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.bank.BankUpdateDTO;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.bank.BankQuery;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.bank.BankOptionVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.bank.BankVO;
import jakarta.annotation.Resource;
import org.junit.jupiter.api.Test;
import org.springframework.http.HttpStatus;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.server.ResponseStatusException;

import java.util.List;
import java.util.Map;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

/**
 * <p>
 * 描述：OA银行信息服务测试（列表、下拉选项、新增、修改、删除）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
class BankTest extends AbstractBizofficeTest {

    @Resource
    IBankService bankService;

    @Test
    @Transactional
    void testAddBank() {
        insertEmployee(BASE_ID + 60, "bank_user");
        loginAs("bank_user");

        BankAddDTO dto = new BankAddDTO();
        dto.setBankName("中国工商银行");
        dto.setAccountName("杭州分公司");
        dto.setAccountNumber("6222000011112222");
        dto.setBusinessFlag(Boolean.TRUE);
        dto.setEnterpriseId(ENTERPRISE_ID);
        dto.setDisabledFlag(Boolean.FALSE);

        assertTrue(bankService.addBank(dto));

        Map<String, Object> row = jdbc.queryForMap("""
                SELECT bank_name, account_number, enterprise_id, create_user_name, deleted_flag
                FROM t_oa_bank WHERE account_number = ?
                """, dto.getAccountNumber());
        System.out.println("新增的银行信息 = " + row);
        assertEquals(ENTERPRISE_ID, ((Number) row.get("enterprise_id")).longValue());
        assertEquals("bank_user", row.get("create_user_name"));
        assertEquals(Boolean.FALSE, row.get("deleted_flag"));
    }

    @Test
    @Transactional
    void testListBank() {
        insertBank(BASE_ID + 61, ENTERPRISE_ID, "中国银行", "6222000033334444", false);
        insertBank(BASE_ID + 62, ENTERPRISE_ID + 100, "建设银行", "6222000055556666", false);

        BankQuery query = new BankQuery();
        query.setEnterpriseId(ENTERPRISE_ID);
        PageDTO<BankVO> page = bankService.listBank(query);
        System.out.println(JSONUtil.toJsonPrettyStr(page));

        assertEquals(1, page.getTotal(), "应按企业过滤");
        assertEquals("中国银行", page.getRows().get(0).getBankName());

        BankQuery keywordQuery = new BankQuery();
        keywordQuery.setEnterpriseId(ENTERPRISE_ID);
        keywordQuery.setKeywords("建设");
        assertEquals(0, bankService.listBank(keywordQuery).getTotal(), "关键字应命中不到其他企业的银行");
    }

    @Test
    @Transactional
    void testListBankOption() {
        insertBank(BASE_ID + 63, ENTERPRISE_ID, "可用银行", "6222000077778888", false);
        insertBank(BASE_ID + 64, ENTERPRISE_ID, "已停用银行", "6222000099990000", true);

        List<BankOptionVO> options = bankService.listBankOption(ENTERPRISE_ID);
        System.out.println(JSONUtil.toJsonPrettyStr(options));
        assertTrue(options.stream().anyMatch(vo -> "可用银行".equals(vo.getBankName())));
        assertFalse(options.stream().anyMatch(vo -> "已停用银行".equals(vo.getBankName())),
                "停用的银行不应出现在下拉选项中");
    }

    @Test
    @Transactional
    void testUpdateBank() {
        insertBank(BASE_ID + 65, ENTERPRISE_ID, "改前银行", "6222000012345678", false);

        BankUpdateDTO dto = new BankUpdateDTO();
        dto.setBankId(BASE_ID + 65);
        dto.setBankName("改后银行");
        dto.setAccountName("改后账户名");
        dto.setAccountNumber("6222000087654321");
        dto.setRemark("备注可清空");
        dto.setBusinessFlag(Boolean.TRUE);
        dto.setEnterpriseId(ENTERPRISE_ID);
        dto.setDisabledFlag(Boolean.TRUE);
        assertTrue(bankService.updateBank(dto));

        Map<String, Object> row = jdbc.queryForMap("""
                SELECT bank_name, account_number, disabled_flag, remark FROM t_oa_bank WHERE bank_id = ?
                """, BASE_ID + 65);
        System.out.println("修改后的银行信息 = " + row);
        assertEquals("改后银行", row.get("bank_name"));
        assertEquals(Boolean.TRUE, row.get("disabled_flag"));

        BankUpdateDTO missing = new BankUpdateDTO();
        missing.setBankId(BASE_ID + 66);
        missing.setBankName("不存在的银行");
        assertFalse(bankService.updateBank(missing), "记录不存在应返回 false");
    }

    @Test
    @Transactional
    void testRemoveBank() {
        insertBank(BASE_ID + 67, ENTERPRISE_ID, "待删除银行", "6222000011110000", false);

        assertTrue(bankService.removeBank(BASE_ID + 67));
        Boolean deleted = jdbc.queryForObject(
                "SELECT deleted_flag FROM t_oa_bank WHERE bank_id = ?", Boolean.class, BASE_ID + 67);
        System.out.println("删除标记 = " + deleted);
        assertEquals(Boolean.TRUE, deleted, "应是逻辑删除");

        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> bankService.removeBank(0L));
        assertEquals(HttpStatus.BAD_REQUEST, ex.getStatusCode());
    }

    private void insertBank(long bankId, long enterpriseId, String bankName, String accountNumber, boolean disabled) {
        jdbc.update("""
                INSERT INTO t_oa_bank (bank_id, bank_name, account_name, account_number, business_flag,
                                       enterprise_id, disabled_flag, create_user_id, create_user_name)
                VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)
                """, bankId, bankName, bankName + "账户", accountNumber, 1,
                enterpriseId, disabled ? 1 : 0, BASE_ID, "测试用户");
    }
}
