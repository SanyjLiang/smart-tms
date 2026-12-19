package com.zeroone.star.j1.menu.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j1.menu.entity.Menu;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.util.List;

@Mapper
public interface MenuMapper extends BaseMapper<Menu> {

    @Select("""
            SELECT DISTINCT e.employee_id
            FROM t_employee e
            WHERE e.deleted_flag = 0
              AND e.leave_flag = 0
              AND (
                e.administrator_flag = 1
                OR EXISTS (
                  SELECT 1
                  FROM t_role_employee re
                  INNER JOIN t_role r ON r.role_id = re.role_id
                  INNER JOIN t_role_menu rm ON rm.role_id = r.role_id
                  WHERE re.employee_id = e.employee_id
                    AND r.enterprise_id = e.enterprise_id
                    AND rm.menu_id = #{menuId}
                )
              )
            """)
    List<Long> selectAffectedEmployeeIdsByMenuId(@Param("menuId") Long menuId);
}
