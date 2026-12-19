package com.zeroone.star.login.entity.role;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 角色菜单关联实体，对应 t_role_menu 表。
 */
@Data
@TableName("t_role_menu")
public class RoleMenu implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "role_menu_id", type = IdType.INPUT)
    private Long roleMenuId;
    private Long roleId;
    private Long menuId;
    private LocalDateTime updateTime;
    private LocalDateTime createTime;
}
