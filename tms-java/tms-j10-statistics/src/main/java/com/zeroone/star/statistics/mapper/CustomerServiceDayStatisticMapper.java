package com.zeroone.star.statistics.mapper;

import com.zeroone.star.statistics.result.EmployeeResult;
import com.zeroone.star.statistics.result.OrderStatisticResult;
import com.zeroone.star.statistics.result.PayOrderStatisticResult;
import com.zeroone.star.statistics.result.WaybillStatisticResult;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.time.LocalDate;
import java.util.List;

/**
 * <p>描述：客服日报连表查询 Mapper（注解 SQL，不污染公共包）</p>
 *
 * @author xiaoyang
 * @version 1.0.0
 */
@Mapper
public interface CustomerServiceDayStatisticMapper {

    /**
     * 查询客服员工列表（角色=客服，通过 t_role.role_code + t_role_employee 关联）
     * 按前端选中的员工ID、部门ID过滤
     */
    @Select({
        "<script>",
        "SELECT e.employee_id AS employeeId, e.actual_name AS actualName,",
        "       d.department_id AS departmentId, d.name AS departmentName,",
        "       d.manager_id AS managerId, m.actual_name AS managerName",
        "FROM t_employee e",
        "LEFT JOIN t_department d ON e.department_id = d.department_id",
        "LEFT JOIN t_employee m ON d.manager_id = m.employee_id",
        "WHERE 1=1",
        "  <if test='enterpriseId != null'>",
        "    AND e.enterprise_id = #{enterpriseId}",
        "  </if>",
        "  AND e.deleted_flag = 0 AND e.leave_flag = 0",
        "  AND EXISTS (SELECT 1 FROM t_role_employee re",
        "              JOIN t_role r ON re.role_id = r.role_id",
        "              WHERE re.employee_id = e.employee_id",
        "                AND r.role_code = #{customerRoleCode})",
        "  <if test='customerServiceIdList != null and customerServiceIdList.size() > 0'>",
        "    AND e.employee_id IN",
        "    <foreach collection='customerServiceIdList' item='id' open='(' separator=',' close=')'>#{id}</foreach>",
        "  </if>",
        "  <if test='departmentId != null'>",
        "    AND e.department_id = #{departmentId}",
        "  </if>",
        "ORDER BY e.employee_id",
        "</script>"
    })
    List<EmployeeResult> selectCustomerEmployees(@Param("enterpriseId") Long enterpriseId,
                                                 @Param("customerRoleCode") String customerRoleCode,
                                                 @Param("customerServiceIdList") List<Long> customerServiceIdList,
                                                 @Param("departmentId") Long departmentId);

    /**
     * 查询部门负责人姓名（用于合计行显示）
     */
    @Select("SELECT actual_name FROM t_employee WHERE employee_id = #{managerId}")
    String selectEmployeeNameById(@Param("managerId") Long managerId);

    /**
     * 订单统计：按客服(create_user_id)分组，按创建时间过滤
     * orderCount=总数，cancelOrderCount=status=70 的数量
     */
    @Select({
        "<script>",
        "SELECT create_user_id AS customerServiceId,",
        "       COUNT(*) AS orderCount,",
        "       SUM(CASE WHEN status = 70 THEN 1 ELSE 0 END) AS cancelOrderCount",
        "FROM t_order",
        "WHERE 1=1",
        "  <if test='enterpriseId != null'>",
        "    AND enterprise_id = #{enterpriseId}",
        "  </if>",
        "  AND deleted_flag = 0",
        "  AND create_time &gt;= #{startDate}",
        "  AND create_time &lt; #{nextDay}",
        "  <if test='employeeIdList != null and employeeIdList.size() > 0'>",
        "    AND create_user_id IN",
        "    <foreach collection='employeeIdList' item='id' open='(' separator=',' close=')'>#{id}</foreach>",
        "  </if>",
        "GROUP BY create_user_id",
        "</script>"
    })
    List<OrderStatisticResult> selectOrderStatistics(@Param("enterpriseId") Long enterpriseId,
                                                     @Param("startDate") LocalDate startDate,
                                                     @Param("nextDay") LocalDate nextDay,
                                                     @Param("employeeIdList") List<Long> employeeIdList);

    /**
     * 运单统计：按客服(create_user_id)分组，排除作废(50)，关联企业名，按创建时间过滤
     * 支持查去年同期（传入去年日期即可）
     */
    @Select({
        "<script>",
        "SELECT w.create_user_id AS customerServiceId,",
        "       COUNT(*) AS waybillCount,",
        "       SUM(w.receive_amount) AS receiveAmount,",
        "       SUM(w.payable_amount) AS payableAmount,",
        "       (SELECT GROUP_CONCAT(DISTINCT e.enterprise_name SEPARATOR ',')",
        "        FROM t_oa_enterprise e",
        "        WHERE e.enterprise_id IN (SELECT DISTINCT enterprise_id FROM t_waybill",
        "                                 WHERE create_user_id = w.create_user_id",
        "                                   AND create_time &gt;= #{startDate}",
        "                                   AND create_time &lt; #{nextDay}",
        "                                   AND waybill_status != 50)",
        "       ) AS enterpriseNames",
        "FROM t_waybill w",
        "WHERE 1=1",
        "  <if test='enterpriseId != null'>",
        "    AND w.enterprise_id = #{enterpriseId}",
        "  </if>",
        "  AND w.waybill_status != 50",
        "  AND w.create_time &gt;= #{startDate}",
        "  AND w.create_time &lt; #{nextDay}",
        "  <if test='employeeIdList != null and employeeIdList.size() > 0'>",
        "    AND w.create_user_id IN",
        "    <foreach collection='employeeIdList' item='id' open='(' separator=',' close=')'>#{id}</foreach>",
        "  </if>",
        "GROUP BY w.create_user_id",
        "</script>"
    })
    List<WaybillStatisticResult> selectWaybillStatistics(@Param("enterpriseId") Long enterpriseId,
                                                         @Param("startDate") LocalDate startDate,
                                                         @Param("nextDay") LocalDate nextDay,
                                                         @Param("employeeIdList") List<Long> employeeIdList);

    /**
     * 付款单统计：按客服(create_user_id)分组，排除作废(50)，按创建时间过滤
     */
    @Select({
        "<script>",
        "SELECT create_user_id AS customerServiceId,",
        "       COUNT(DISTINCT pay_order_id) AS payOrderCount,",
        "       SUM(payable_total_amount) AS payableAmount",
        "FROM t_pay_order",
        "WHERE 1=1",
        "  <if test='enterpriseId != null'>",
        "    AND enterprise_id = #{enterpriseId}",
        "  </if>",
        "  AND pay_order_status != 50",
        "  AND create_time &gt;= #{startDate}",
        "  AND create_time &lt; #{nextDay}",
        "  <if test='employeeIdList != null and employeeIdList.size() > 0'>",
        "    AND create_user_id IN",
        "    <foreach collection='employeeIdList' item='id' open='(' separator=',' close=')'>#{id}</foreach>",
        "  </if>",
        "GROUP BY create_user_id",
        "</script>"
    })
    List<PayOrderStatisticResult> selectPayOrderStatistics(@Param("enterpriseId") Long enterpriseId,
                                                           @Param("startDate") LocalDate startDate,
                                                           @Param("nextDay") LocalDate nextDay,
                                                           @Param("employeeIdList") List<Long> employeeIdList);
}
