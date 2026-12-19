package com.zeroone.star.bizoffice;

import cn.hutool.json.JSONUtil;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.bizoffice.mapper.performance.EmployeeSalesTargetMapper;
import com.zeroone.star.bizoffice.service.performance.EmployeeSalesTargetService;
import com.zeroone.star.project.dto.j4.bizoffice.performance.EmployeeSalesTargetAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.performance.EmployeeSalesTargetModifyDTO;
import com.zeroone.star.project.query.j4.bizoffice.performance.EmployeeSalesTargetQuery;
import com.zeroone.star.project.vo.j4.bizoffice.performance.EmployeeSalesTargetVO;
import jakarta.annotation.Resource;
import org.junit.jupiter.api.Test;
import org.springframework.http.HttpStatus;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.server.ResponseStatusException;

import java.math.BigDecimal;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

/**
 * <p>
 * 描述：员工业绩目标测试（鉴权拦截 + 列表/详情查询）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
class EmployeeSalesTargetTest extends AbstractBizofficeTest {

    @Resource
    EmployeeSalesTargetService employeeSalesTargetService;

    @Resource
    EmployeeSalesTargetMapper employeeSalesTargetMapper;

    @Test
    void testServiceRequiresToken() {
        anonymous();

        EmployeeSalesTargetQuery query = new EmployeeSalesTargetQuery();
        ResponseStatusException pageList = assertThrows(ResponseStatusException.class,
                () -> employeeSalesTargetService.pageList(query));
        assertEquals(HttpStatus.UNAUTHORIZED, pageList.getStatusCode());

        ResponseStatusException detail = assertThrows(ResponseStatusException.class,
                () -> employeeSalesTargetService.getDetail(BASE_ID + 150));
        assertEquals(HttpStatus.UNAUTHORIZED, detail.getStatusCode());

        EmployeeSalesTargetAddDTO addDTO = new EmployeeSalesTargetAddDTO();
        addDTO.setEmployeeId(BASE_ID + 151);
        addDTO.setYear(2026);
        addDTO.setMonth(12);
        addDTO.setTarget(new BigDecimal("100000"));
        ResponseStatusException add = assertThrows(ResponseStatusException.class,
                () -> employeeSalesTargetService.add(addDTO));
        assertEquals(HttpStatus.UNAUTHORIZED, add.getStatusCode());

        EmployeeSalesTargetModifyDTO modifyDTO = new EmployeeSalesTargetModifyDTO();
        modifyDTO.setTargetId(BASE_ID + 150);
        ResponseStatusException modify = assertThrows(ResponseStatusException.class,
                () -> employeeSalesTargetService.modify(modifyDTO));
        assertEquals(HttpStatus.UNAUTHORIZED, modify.getStatusCode());

        ResponseStatusException remove = assertThrows(ResponseStatusException.class,
                () -> employeeSalesTargetService.remove(BASE_ID + 150));
        assertEquals(HttpStatus.UNAUTHORIZED, remove.getStatusCode());
        System.out.println("业绩目标接口无凭证时均返回 401");
    }

    @Test
    @Transactional
    void testSelectTargetPage() {
        insertEmployee(BASE_ID + 151, "target_user");
        insertTarget(BASE_ID + 152, ENTERPRISE_ID, BASE_ID + 151, 2026, 12);
        insertTarget(BASE_ID + 153, ENTERPRISE_ID + 100, BASE_ID + 151, 2026, 12);

        EmployeeSalesTargetQuery query = new EmployeeSalesTargetQuery();
        Page<EmployeeSalesTargetVO> page = new Page<>(1, 10);
        employeeSalesTargetMapper.selectTargetPage(page, query, ENTERPRISE_ID);
        System.out.println("业绩目标分页 = " + JSONUtil.toJsonPrettyStr(page.getRecords()));

        assertEquals(1, page.getRecords().size(), "只应查到本企业的业绩目标");
        assertEquals(BASE_ID + 151, page.getRecords().get(0).getEmployeeId().longValue());
    }

    @Test
    @Transactional
    void testSelectTargetDetail() {
        insertEmployee(BASE_ID + 154, "target_detail");
        insertTarget(BASE_ID + 155, ENTERPRISE_ID, BASE_ID + 154, 2026, 11);

        EmployeeSalesTargetVO detail = employeeSalesTargetMapper.selectTargetDetail(BASE_ID + 155, ENTERPRISE_ID);
        System.out.println("业绩目标详情 = " + JSONUtil.toJsonStr(detail));
        assertNotNull(detail);
        assertEquals(2026, detail.getYear().intValue());

        assertNull(employeeSalesTargetMapper.selectTargetDetail(BASE_ID + 155, ENTERPRISE_ID + 1),
                "跨企业不应查到详情");
    }

    @Test
    @Transactional
    void testTargetTableInsertAndQuery() {
        insertEmployee(BASE_ID + 156, "target_row");
        insertTarget(BASE_ID + 157, ENTERPRISE_ID, BASE_ID + 156, 2025, 1);

        List<Integer> years = jdbc.queryForList(
                "SELECT year FROM t_employee_sales_target WHERE target_id = ?", Integer.class, BASE_ID + 157);
        assertTrue(years.contains(2025));
    }

    private void insertTarget(long targetId, long enterpriseId, long employeeId, int year, int month) {
        jdbc.update("""
                INSERT INTO t_employee_sales_target (target_id, enterprise_id, employee_id, year, month,
                                                     target, remark, update_name)
                VALUES (?, ?, ?, ?, ?, ?, ?, ?)
                """, targetId, enterpriseId, employeeId, year, month,
                new BigDecimal("50000.00"), "测试目标", "管理员");
    }
}
