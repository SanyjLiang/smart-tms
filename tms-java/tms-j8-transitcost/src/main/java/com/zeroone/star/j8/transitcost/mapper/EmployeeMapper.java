package com.zeroone.star.j8.transitcost.mapper;

import com.zeroone.star.j8.transitcost.entity.Employee;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

/**
 * <p>
 * 员工表 Mapper（仅提供费用模块需要的查询）
 * </p>
 *
 * @author changmeng
 * @since 2026-11-24
 */
public interface EmployeeMapper {

    /**
     * 按登录名查询员工的所属企业
     *
     * @param loginName 登录账号
     * @return 员工信息，未找到返回 null
     */
    @Select("select employee_id, login_name, enterprise_id, administrator_flag "
            + "from t_employee where login_name = #{loginName} and deleted_flag = 0 limit 1")
    Employee selectByLoginName(@Param("loginName") String loginName);
}
