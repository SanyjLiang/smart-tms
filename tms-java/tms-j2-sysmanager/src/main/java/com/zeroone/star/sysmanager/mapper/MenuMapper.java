package com.zeroone.star.sysmanager.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.sysmanager.entity.Menu;
import org.apache.ibatis.annotations.Delete;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.util.List;

/**
 * <p>描述：菜单表 Mapper 接口</p>
 *
 * @author xuegong
 * @version 1.0.0
 */
public interface MenuMapper extends BaseMapper<Menu> {
    /**
     * 菜单是低频写入的配置树。按主键顺序锁定结构字段，在事务中检查、修改，
     * 防止并发移动形成环，以及新增子菜单与删除父菜单的竞态。
     * 只读取结构校验需要的四列，不读取权限文本等大字段。
     */
    @Select("SELECT menu_id, parent_id, menu_type, platform_flag FROM t_menu "
            + "WHERE deleted_flag = 0 ORDER BY menu_id FOR UPDATE")
    List<Menu> selectStructureForUpdate();

    @Delete("DELETE FROM t_role_menu WHERE menu_id = #{menuId}")
    int deleteRoleLinks(@Param("menuId") Long menuId);

    @Delete("DELETE FROM t_employee_menu WHERE menu_id = #{menuId}")
    int deleteEmployeeLinks(@Param("menuId") Long menuId);
}
