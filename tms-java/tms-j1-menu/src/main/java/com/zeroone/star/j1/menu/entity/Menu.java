package com.zeroone.star.j1.menu.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

@Data
@TableName("t_menu")
public class Menu {
    @TableId(value = "menu_id", type = IdType.ASSIGN_ID)
    private Long menuId;

    private Long createUserId;

    private Long updateUserId;

    private String menuName;
    private Integer menuType;
    private Long parentId;
    private Integer sort;
    private Integer deletedFlag;

    private Integer platformFlag;
    private Integer visibleFlag;
    private String path;
    private String component;
    private String permsIdentifier;

    private String icon;
    private Integer disabledFlag;
    private Integer frameFlag;
    private Integer cacheFlag;
    private String perms;
    private Long contextMenuId;
}
