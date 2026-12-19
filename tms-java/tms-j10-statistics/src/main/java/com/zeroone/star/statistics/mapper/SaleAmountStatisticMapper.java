package com.zeroone.star.statistics.mapper;

import com.zeroone.star.project.dto.j10.sale.EmployeeDTO;
import com.zeroone.star.project.dto.j10.sale.SaleAmountAggregateDTO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.time.LocalDate;
import java.util.Collection;
import java.util.List;

/**
 * <p>
 * 描述：销售收入成本明细表数据访问
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
@Mapper
public interface SaleAmountStatisticMapper {

    /**
     * 查询系统配置值（销售角色编码优先取 t_system_config 配置）
     *
     * @param configKey 配置键
     * @return 配置值
     */
    @Select("SELECT config_value FROM t_system_config WHERE config_key = #{configKey} LIMIT 1")
    String selectSystemConfigValue(@Param("configKey") String configKey);

    /**
     * 查询指定角色下的销售员工，可按企业、部门过滤
     *
     * @param enterpriseId 企业ID，可为空
     * @param roleCode     角色编码
     * @param departmentId 部门ID，可为空
     * @return 销售员工列表
     */
    @Select({
            "<script>",
            "SELECT e.employee_id AS employeeId,",
            "       e.actual_name AS employeeName,",
            "       e.department_id AS departmentId,",
            "       d.name AS departmentName",
            "FROM t_employee e",
            "INNER JOIN t_department d ON d.department_id = e.department_id",
            "INNER JOIN t_role_employee re ON re.employee_id = e.employee_id",
            "INNER JOIN t_role r ON r.role_id = re.role_id",
            "WHERE e.deleted_flag = 0",
            "  AND e.disabled_flag = 0",
            "  AND e.leave_flag = 0",
            "  AND r.role_code = #{roleCode}",
            "  <if test='enterpriseId != null'>",
            "    AND e.enterprise_id = #{enterpriseId}",
            "  </if>",
            "  <if test='departmentId != null'>",
            "    AND e.department_id = #{departmentId}",
            "  </if>",
            "GROUP BY e.employee_id, e.actual_name, e.department_id, d.name",
            "ORDER BY e.department_id, e.employee_id",
            "</script>"
    })
    List<EmployeeDTO> selectSalesEmployees(@Param("enterpriseId") Long enterpriseId,
                                           @Param("roleCode") String roleCode,
                                           @Param("departmentId") Long departmentId);

    /**
     * 按销售汇总指定业务月份的应收应付及税金
     *
     * @param employeeIds   销售员工ID集合
     * @param queryDate     业务月份
     * @param excludeStatus 排除的运单状态
     * @return 收入成本汇总
     */
    @Select({
            "<script>",
            "SELECT o.manager_id AS employeeId,",
            "       COALESCE(SUM(w.receive_amount), 0) AS receiveAmount,",
            "       COALESCE(SUM(w.payable_amount), 0) AS payableAmount,",
            "       COALESCE(SUM(c.expense_amount), 0) AS expenseAmount,",
            "       COALESCE(SUM(w.salary_amount), 0) AS salaryAmount,",
            "       COALESCE(SUM(w.car_cost_amount), 0) AS carCostAmount,",
            "       ROUND(SUM(w.receive_amount / (100 + IFNULL(w.tax_point, 0)) * IFNULL(w.tax_point, 0)), 2) AS taxAmount",
            "FROM t_waybill w",
            "INNER JOIN t_order o ON o.order_id = w.order_id",
            "LEFT JOIN (SELECT waybill_id, SUM(cost_amount) AS expense_amount",
            "           FROM t_waybill_cost",
            "           GROUP BY waybill_id) c ON c.waybill_id = w.waybill_id",
            "WHERE w.waybill_status &lt;&gt; #{excludeStatus}",
            "  AND DATE_FORMAT(w.business_date, '%Y-%m-01') = DATE_FORMAT(#{queryDate}, '%Y-%m-01')",
            "  AND o.manager_id IN",
            "  <foreach collection='employeeIds' item='item' open='(' close=')' separator=','>",
            "    #{item}",
            "  </foreach>",
            "GROUP BY o.manager_id",
            "</script>"
    })
    List<SaleAmountAggregateDTO> selectSaleAmountAggregate(@Param("employeeIds") Collection<Long> employeeIds,
                                                           @Param("queryDate") LocalDate queryDate,
                                                           @Param("excludeStatus") Integer excludeStatus);
}
