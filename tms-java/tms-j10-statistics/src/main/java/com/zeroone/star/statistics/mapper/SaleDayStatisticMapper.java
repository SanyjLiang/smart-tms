package com.zeroone.star.statistics.mapper;

import com.zeroone.star.project.dto.j10.sale.DepartmentManagerDTO;
import com.zeroone.star.project.dto.j10.sale.EmployeeAmountDTO;
import com.zeroone.star.project.dto.j10.sale.EmployeeDTO;
import com.zeroone.star.project.dto.j10.sale.SaleDayAggregateDTO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.time.LocalDate;
import java.util.Collection;
import java.util.List;

/**
 * <p>
 * 描述：销售日报表数据访问
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
@Mapper
public interface SaleDayStatisticMapper {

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
     * 按员工汇总指定日期范围内的业绩目标
     *
     * @param employeeIds 员工ID集合
     * @param startDate   开始日期
     * @param endDate     结束日期
     * @return 员工目标金额列表
     */
    @Select({
            "<script>",
            "SELECT employee_id AS employeeId, SUM(target) AS amount",
            "FROM t_employee_sales_target",
            "WHERE (year &gt; YEAR(#{startDate})",
            "    OR (year = YEAR(#{startDate}) AND month &gt;= MONTH(#{startDate})))",
            "  AND (year &lt; YEAR(#{endDate})",
            "    OR (year = YEAR(#{endDate}) AND month &lt;= MONTH(#{endDate})))",
            "  AND employee_id IN",
            "  <foreach collection='employeeIds' item='item' open='(' close=')' separator=','>",
            "    #{item}",
            "  </foreach>",
            "GROUP BY employee_id",
            "</script>"
    })
    List<EmployeeAmountDTO> sumTargetByEmployee(@Param("employeeIds") Collection<Long> employeeIds,
                                                @Param("startDate") LocalDate startDate,
                                                @Param("endDate") LocalDate endDate);

    /**
     * 查询部门负责人信息
     *
     * @param departmentIds 部门ID集合
     * @return 部门负责人列表
     */
    @Select({
            "<script>",
            "SELECT d.department_id AS departmentId,",
            "       d.manager_id AS managerId,",
            "       e.actual_name AS managerName",
            "FROM t_department d",
            "LEFT JOIN t_employee e ON e.employee_id = d.manager_id",
            "WHERE d.department_id IN",
            "  <foreach collection='departmentIds' item='item' open='(' close=')' separator=','>",
            "    #{item}",
            "  </foreach>",
            "</script>"
    })
    List<DepartmentManagerDTO> selectManagers(@Param("departmentIds") Collection<Long> departmentIds);

    /**
     * 按销售汇总指定日期范围内的运单及费用
     *
     * @param employeeIds   销售员工ID集合
     * @param startDate     开始日期
     * @param endDate       结束日期
     * @param excludeStatus 排除的运单状态
     * @return 运单及费用汇总
     */
    @Select({
            "<script>",
            "SELECT o.manager_id AS employeeId,",
            "       COUNT(DISTINCT w.waybill_id) AS waybillCount,",
            "       COALESCE(SUM(w.receive_amount), 0) AS receiveAmount,",
            "       COALESCE(SUM(c.freight_amount), 0) AS freightAmount,",
            "       COALESCE(SUM(c.oil_card_amount), 0) AS oilCardAmount,",
            "       COALESCE(SUM(c.exception_amount), 0) AS exceptionAmount,",
            "       COALESCE(SUM(w.salary_amount), 0) AS salaryAmount,",
            "       COALESCE(SUM(w.car_cost_amount), 0) AS carCostAmount,",
            "       COALESCE(SUM(w.profit_amount), 0) AS profitAmount",
            "FROM t_waybill w",
            "INNER JOIN t_order o ON o.order_id = w.order_id",
            "LEFT JOIN (SELECT waybill_id,",
            "                  SUM(CASE WHEN cost_item_category = 1 THEN cost_amount ELSE 0 END) AS freight_amount,",
            "                  SUM(CASE WHEN cost_item_category = 15 THEN cost_amount ELSE 0 END) AS oil_card_amount,",
            "                  SUM(CASE WHEN cost_item_category IN (10, 100) THEN cost_amount ELSE 0 END) AS exception_amount",
            "           FROM t_waybill_cost",
            "           GROUP BY waybill_id) c ON c.waybill_id = w.waybill_id",
            "WHERE w.waybill_status &lt;&gt; #{excludeStatus}",
            "  AND DATE_FORMAT(w.create_time, '%Y-%m-%d') &gt;= DATE_FORMAT(#{startDate}, '%Y-%m-%d')",
            "  AND DATE_FORMAT(w.create_time, '%Y-%m-%d') &lt;= DATE_FORMAT(#{endDate}, '%Y-%m-%d')",
            "  AND o.manager_id IN",
            "  <foreach collection='employeeIds' item='item' open='(' close=')' separator=','>",
            "    #{item}",
            "  </foreach>",
            "GROUP BY o.manager_id",
            "</script>"
    })
    List<SaleDayAggregateDTO> selectSaleDayAggregate(@Param("employeeIds") Collection<Long> employeeIds,
                                                     @Param("startDate") LocalDate startDate,
                                                     @Param("endDate") LocalDate endDate,
                                                     @Param("excludeStatus") Integer excludeStatus);
}
