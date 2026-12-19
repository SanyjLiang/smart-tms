package com.zeroone.star.bizoffice;

import cn.hutool.json.JSONUtil;
import com.zeroone.star.bizoffice.service.enterprise.invoice.IInvoiceService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.invoice.InvoiceAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.invoice.InvoiceUpdateDTO;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.invoice.InvoiceQuery;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.invoice.InvoiceVO;
import jakarta.annotation.Resource;
import org.junit.jupiter.api.Test;
import org.springframework.http.HttpStatus;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.server.ResponseStatusException;

import java.util.Map;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

/**
 * <p>
 * 描述：发票信息服务测试（新增、分页、修改、删除）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
class InvoiceTest extends AbstractBizofficeTest {

    @Resource
    IInvoiceService invoiceService;

    @Test
    @Transactional
    void testAddInvoice() {
        insertEmployee(BASE_ID + 70, "invoice_user");
        loginAs("invoice_user");

        InvoiceAddDTO dto = new InvoiceAddDTO();
        dto.setInvoiceHeads("杭州分公司");
        dto.setTaxpayerIdentificationNumber("91330100INV001");
        dto.setAccountNumber("6222000000000001");
        dto.setBankName("中国银行");
        dto.setDisabledFlag(Boolean.FALSE);
        dto.setRemark("新增发票");
        dto.setEnterpriseId(ENTERPRISE_ID);

        assertTrue(invoiceService.addInvoice(dto));

        Map<String, Object> row = jdbc.queryForMap("""
                SELECT invoice_heads, enterprise_id, create_user_name, deleted_flag
                FROM t_oa_invoice WHERE taxpayer_identification_number = ?
                """, dto.getTaxpayerIdentificationNumber());
        System.out.println("新增的发票 = " + row);
        assertEquals(ENTERPRISE_ID, ((Number) row.get("enterprise_id")).longValue());
        assertEquals("invoice_user", row.get("create_user_name"));
        assertEquals(Boolean.FALSE, row.get("deleted_flag"));
    }

    @Test
    @Transactional
    void testListInvoicePage() {
        insertInvoice(BASE_ID + 71, ENTERPRISE_ID, "本企业发票");
        insertInvoice(BASE_ID + 72, ENTERPRISE_ID + 100, "其他企业发票");

        InvoiceQuery query = new InvoiceQuery();
        query.setEnterpriseId(ENTERPRISE_ID);
        PageDTO<InvoiceVO> page = invoiceService.listInvoicePage(query);
        System.out.println(JSONUtil.toJsonPrettyStr(page));

        assertEquals(1, page.getTotal(), "应按企业过滤");
        assertEquals("本企业发票", page.getRows().get(0).getInvoiceHeads());

        InvoiceQuery keywordQuery = new InvoiceQuery();
        keywordQuery.setEnterpriseId(ENTERPRISE_ID);
        keywordQuery.setKeywords("其他企业");
        assertEquals(0, invoiceService.listInvoicePage(keywordQuery).getTotal());
    }

    @Test
    @Transactional
    void testUpdateInvoice() {
        insertEmployee(BASE_ID + 73, "invoice_edit");
        loginAs("invoice_edit");
        insertInvoice(BASE_ID + 74, ENTERPRISE_ID, "改前发票");

        InvoiceUpdateDTO dto = new InvoiceUpdateDTO();
        dto.setInvoiceId(BASE_ID + 74);
        dto.setInvoiceHeads("改后发票");
        dto.setTaxpayerIdentificationNumber("91330100INV002");
        dto.setAccountNumber("6222000000000002");
        dto.setBankName("工商银行");
        dto.setDisabledFlag(Boolean.TRUE);
        dto.setRemark("改后备注");
        dto.setEnterpriseId(ENTERPRISE_ID);
        invoiceService.updateInvoice(dto);

        Map<String, Object> row = jdbc.queryForMap("""
                SELECT invoice_heads, bank_name, disabled_flag FROM t_oa_invoice WHERE invoice_id = ?
                """, BASE_ID + 74);
        System.out.println("修改后的发票 = " + row);
        assertEquals("改后发票", row.get("invoice_heads"));
        assertEquals(Boolean.TRUE, row.get("disabled_flag"));

        // 相同内容重复提交不应报错
        invoiceService.updateInvoice(dto);

        InvoiceUpdateDTO missing = new InvoiceUpdateDTO();
        missing.setInvoiceId(BASE_ID + 79);
        missing.setEnterpriseId(ENTERPRISE_ID);
        ResponseStatusException notFound = assertThrows(ResponseStatusException.class,
                () -> invoiceService.updateInvoice(missing));
        System.out.println("发票不存在异常 = " + notFound.getStatusCode());
        assertEquals(HttpStatus.NOT_FOUND, notFound.getStatusCode());

        InvoiceUpdateDTO cross = new InvoiceUpdateDTO();
        cross.setInvoiceId(BASE_ID + 74);
        cross.setEnterpriseId(ENTERPRISE_ID + 100);
        ResponseStatusException forbidden = assertThrows(ResponseStatusException.class,
                () -> invoiceService.updateInvoice(cross));
        assertEquals(HttpStatus.FORBIDDEN, forbidden.getStatusCode());

        InvoiceUpdateDTO illegal = new InvoiceUpdateDTO();
        illegal.setInvoiceId(0L);
        illegal.setEnterpriseId(ENTERPRISE_ID);
        ResponseStatusException badRequest = assertThrows(ResponseStatusException.class,
                () -> invoiceService.updateInvoice(illegal));
        assertEquals(HttpStatus.BAD_REQUEST, badRequest.getStatusCode());
    }

    @Test
    @Transactional
    void testRemoveInvoice() {
        insertEmployee(BASE_ID + 75, "invoice_remove");
        loginAs("invoice_remove");
        insertInvoice(BASE_ID + 76, ENTERPRISE_ID, "待删除发票");

        invoiceService.removeInvoice(BASE_ID + 76);
        Boolean deleted = jdbc.queryForObject(
                "SELECT deleted_flag FROM t_oa_invoice WHERE invoice_id = ?", Boolean.class, BASE_ID + 76);
        System.out.println("删除标记 = " + deleted);
        assertEquals(Boolean.TRUE, deleted);

        ResponseStatusException notFound = assertThrows(ResponseStatusException.class,
                () -> invoiceService.removeInvoice(BASE_ID + 77));
        assertEquals(HttpStatus.NOT_FOUND, notFound.getStatusCode());
    }

    private void insertInvoice(long invoiceId, long enterpriseId, String heads) {
        jdbc.update("""
                INSERT INTO t_oa_invoice (invoice_id, invoice_heads, taxpayer_identification_number,
                                          account_number, bank_name, enterprise_id,
                                          create_user_id, create_user_name)
                VALUES (?, ?, ?, ?, ?, ?, ?, ?)
                """, invoiceId, heads, "91330100" + invoiceId, "62220000" + invoiceId,
                "中国银行", enterpriseId, BASE_ID, "测试用户");
    }
}
