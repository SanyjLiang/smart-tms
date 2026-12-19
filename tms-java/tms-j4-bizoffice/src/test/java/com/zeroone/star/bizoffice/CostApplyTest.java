package com.zeroone.star.bizoffice;

import cn.hutool.json.JSONUtil;
import com.zeroone.star.bizoffice.service.costapply.CostApplyService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.costapply.CostApplyAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.costapply.CostApplyItemDTO;
import com.zeroone.star.project.query.j4.bizoffice.costapply.CostApplyQuery;
import com.zeroone.star.project.vo.j4.bizoffice.costapply.CostApplyDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.costapply.CostApplyVO;
import jakarta.annotation.Resource;
import org.junit.jupiter.api.Test;
import org.springframework.http.HttpStatus;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.server.ResponseStatusException;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.Date;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

/**
 * <p>
 * 描述：费用申请服务测试（新建、列表、详情、审核、批量审核）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
class CostApplyTest extends AbstractBizofficeTest {

    @Resource
    CostApplyService costApplyService;

    @Test
    @Transactional
    void testCreateCostApply() {
        insertDepartment(BASE_ID + 90, "财务部");
        insertEmployee(BASE_ID + 91, "cost_user");
        loginAs("cost_user");

        CostApplyAddDTO dto = new CostApplyAddDTO();
        dto.setApplyDate(new Date());
        dto.setDepartmentId(BASE_ID + 90);
        dto.setApplyUserId(BASE_ID + 91);
        dto.setRemark("差旅费用");
        dto.setItemList(List.of(
                item("高铁票", new BigDecimal("120.50"), "杭州-上海"),
                item("住宿费", new BigDecimal("380.00"), "一晚")));

        costApplyService.createCostApply(dto);

        List<java.util.Map<String, Object>> applies = jdbc.queryForList(
                "SELECT apply_id, apply_no, status, total_amount FROM t_oa_cost_apply WHERE create_user_id = ?", BASE_ID);
        System.out.println("新建的费用申请 = " + applies);
        assertEquals(1, applies.size(), "主表应写入一行");
        assertEquals(1, ((Number) applies.get(0).get("status")).intValue(), "新建应为待审核状态");
        assertEquals(0, new BigDecimal("500.50").compareTo((BigDecimal) applies.get(0).get("total_amount")),
                "申请金额应为明细合计");

        Long applyId = ((Number) applies.get(0).get("apply_id")).longValue();
        Integer itemCount = jdbc.queryForObject(
                "SELECT COUNT(*) FROM t_oa_cost_apply_item WHERE apply_id = ?", Integer.class, applyId);
        assertEquals(2, itemCount, "明细应写入两行");
    }

    @Test
    void testCreateCostApplyWithoutLogin() {
        anonymous();
        CostApplyAddDTO dto = new CostApplyAddDTO();
        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> costApplyService.createCostApply(dto));
        System.out.println("未登录异常 = " + ex.getStatusCode());
        assertEquals(HttpStatus.UNAUTHORIZED, ex.getStatusCode());
    }

    @Test
    @Transactional
    void testQueryCostApplyList() {
        insertDepartment(BASE_ID + 92, "运营部");
        insertEmployee(BASE_ID + 93, "cost_query");
        loginAs("cost_query");
        insertCostApply(BASE_ID + 94, "FYSQ202601010001", ENTERPRISE_ID, BASE_ID + 92, 1);
        insertCostApply(BASE_ID + 95, "FYSQ202601010002", ENTERPRISE_ID + 100, BASE_ID + 92, 1);

        CostApplyQuery query = new CostApplyQuery();
        PageDTO<CostApplyVO> page = costApplyService.queryCostApplyList(query);
        System.out.println(JSONUtil.toJsonPrettyStr(page));
        assertEquals(1, page.getTotal(), "只应查到本企业的费用申请");
        assertEquals("FYSQ202601010001", page.getRows().get(0).getApplyNo());
    }

    @Test
    @Transactional
    void testCostApplyDetail() {
        insertDepartment(BASE_ID + 96, "市场部");
        long applyId = BASE_ID + 97;
        insertCostApply(applyId, "FYSQ202601010003", ENTERPRISE_ID, BASE_ID + 96, 1);
        jdbc.update("""
                INSERT INTO t_oa_cost_apply_item (apply_item_id, apply_id, apply_item_name, apply_amount, remark)
                VALUES (?, ?, ?, ?, ?), (?, ?, ?, ?, ?)
                """, BASE_ID + 98, applyId, "餐费", new BigDecimal("60.00"), "午饭",
                BASE_ID + 99, applyId, "打车费", new BigDecimal("40.00"), "往返");

        CostApplyDetailVO detail = costApplyService.costApplyDetail("FYSQ202601010003");
        System.out.println(JSONUtil.toJsonPrettyStr(detail));
        assertNotNull(detail);
        assertEquals("市场部", detail.getDeptName());
        assertEquals(2, detail.getItemList().size());
        assertEquals(1, detail.getItemList().get(0).getSort().intValue());

        assertNull(costApplyService.costApplyDetail("FYSQ-NOT-EXIST"), "不存在的编号应返回 null");
    }

    @Test
    @Transactional
    void testAuditCostApply() {
        long applyId = BASE_ID + 100;
        insertCostApply(applyId, "FYSQ202601010004", ENTERPRISE_ID, BASE_ID + 96, 1);

        costApplyService.auditCostApply(applyId, 2);
        Integer status = jdbc.queryForObject(
                "SELECT status FROM t_oa_cost_apply WHERE apply_id = ?", Integer.class, applyId);
        System.out.println("审核后的状态 = " + status);
        assertEquals(2, status.intValue());
    }

    @Test
    void testBatchAuditCostApply() {
        long first = BASE_ID + 101;
        long second = BASE_ID + 102;
        // 批量审核内部用 REQUIRES_NEW 独立事务，造数必须在事务外提交，否则会与外层事务互相等锁
        insertCostApply(first, "FYSQ202601010005", ENTERPRISE_ID, BASE_ID + 96, 1);
        insertCostApply(second, "FYSQ202601010006", ENTERPRISE_ID, BASE_ID + 96, 1);
        try {
            List<String> failed = costApplyService.batchAuditCostApply(List.of(first, second), 3);
            System.out.println("批量审核失败项 = " + failed);

            assertTrue(failed.isEmpty(), "全部存在时不应有失败项");
            assertEquals(2, jdbc.queryForObject(
                    "SELECT COUNT(*) FROM t_oa_cost_apply WHERE apply_id IN (?, ?) AND status = 3",
                    Integer.class, first, second).intValue());
        } finally {
            jdbc.update("DELETE FROM t_oa_cost_apply WHERE apply_id IN (?, ?)", first, second);
        }
    }

    private CostApplyItemDTO item(String name, BigDecimal amount, String remark) {
        CostApplyItemDTO item = new CostApplyItemDTO();
        item.setApplyItemName(name);
        item.setApplyAmount(amount);
        item.setRemark(remark);
        return item;
    }

    private void insertDepartment(long departmentId, String name) {
        jdbc.update("""
                INSERT INTO t_department (department_id, name, parent_id, enterprise_id, sort)
                VALUES (?, ?, ?, ?, ?)
                """, departmentId, name, 0, ENTERPRISE_ID, 1);
    }

    private void insertCostApply(long applyId, String applyNo, long enterpriseId, long departmentId, int status) {
        jdbc.update("""
                INSERT INTO t_oa_cost_apply (apply_id, apply_no, apply_date, status, enterprise_id,
                                             department_id, apply_user_id, total_amount, remark,
                                             create_user_id, create_user_name)
                VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
                """, applyId, applyNo, LocalDateTime.now(), status, enterpriseId,
                departmentId, BASE_ID + 91, new BigDecimal("100.00"), "测试费用",
                BASE_ID, "测试用户");
    }
}
