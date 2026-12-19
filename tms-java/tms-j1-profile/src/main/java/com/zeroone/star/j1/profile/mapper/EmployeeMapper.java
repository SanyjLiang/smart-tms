package com.zeroone.star.j1.profile.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j1.profile.entity.Employee;
import com.zeroone.star.project.vo.login.PermissionVO;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.util.List;

/**
 * <p>
 * 描述：员工表数据访问
 * <p>
 * 除基础增删改查外，额外提供「按员工查按钮权限」的查询：
 * 权限点来自 t_role_employee → t_role_menu → t_menu 的串联，
 * 只取 menu_type = 3（按钮）且 perms_identifier 非空的记录。
 * <p>
 * 去重使用 GROUP BY 而不是 SELECT DISTINCT：MySQL 8 下 DISTINCT 与
 * {@code ORDER BY m.menu_id}（未出现在选择列表）冲突，会报
 * "Expression #2 of ORDER BY clause is not in SELECT list"。
 * </p>
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j1-MYFeng66
 * @version 1.0.0
 */
public interface EmployeeMapper extends BaseMapper<Employee> {

    /**
     * 查询指定员工通过角色获得的全部按钮权限。
     * <p>
     * 说明：t_menu 的 perms 存后端接口标识（如 MenuController.queryMenuList），
     * 前端做按钮显隐用的是 perms_identifier（如 system:menu:Query），
     * 因此取 perms_identifier 作为权限编码；归属菜单取 parent_id
     * （父级即按钮所在页面菜单），不用 context_menu_id —— 实测该字段大量为空或指向无关菜单。
     * </p>
     *
     * @param employeeId 员工编号
     * @return 权限列表，无权限时返回空集合
     */
    @Select("""
            SELECT m.perms_identifier AS code,
                   m.menu_name        AS name,
                   m.parent_id        AS menuId
            FROM t_role_employee re
            JOIN t_role_menu rm ON rm.role_id = re.role_id
            JOIN t_menu m ON m.menu_id = rm.menu_id
            WHERE re.employee_id = #{employeeId}
              AND m.menu_type = 3
              AND m.perms_identifier IS NOT NULL
              AND m.perms_identifier <> ''
              AND m.deleted_flag = 0
              AND m.disabled_flag = 0
            GROUP BY m.perms_identifier, m.menu_name, m.parent_id
            ORDER BY m.parent_id, MIN(m.menu_id)
            """)
    List<PermissionVO> selectPermissionsByEmployeeId(@Param("employeeId") Long employeeId);

    /**
     * 查询系统中全部按钮权限（超级管理员使用）。
     * <p>
     * t_employee.administrator_flag = 1 的账号在库里没有角色绑定记录，
     * 若只按角色关联查询会得到空权限，导致超管登录后看不到任何按钮。
     * </p>
     *
     * @return 全部按钮权限
     */
    @Select("""
            SELECT m.perms_identifier AS code,
                   m.menu_name        AS name,
                   m.parent_id        AS menuId
            FROM t_menu m
            WHERE m.menu_type = 3
              AND m.perms_identifier IS NOT NULL
              AND m.perms_identifier <> ''
              AND m.deleted_flag = 0
              AND m.disabled_flag = 0
            GROUP BY m.perms_identifier, m.menu_name, m.parent_id
            ORDER BY m.parent_id, MIN(m.menu_id)
            """)
    List<PermissionVO> selectAllPermissions();
}
