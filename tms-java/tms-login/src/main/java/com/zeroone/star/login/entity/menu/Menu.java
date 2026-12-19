package com.zeroone.star.login.entity.menu;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 正式菜单实体，对应 t_menu 表。
 */
@Data
@TableName("t_menu")
public class Menu implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "menu_id", type = IdType.INPUT)
    private Long menuId;
    private String menuName;
    private Integer menuType;
    private Integer platformFlag;
    private Long parentId;
    private Integer sort;
    private String path;
    private String component;
    private String perms;
    private String permsIdentifier;
    private String icon;
    private Long contextMenuId;
    private Integer frameFlag;
    private Integer cacheFlag;
    private Integer visibleFlag;
    private Integer disabledFlag;
    private Integer deletedFlag;
    private Long createUserId;
    private LocalDateTime createTime;
    private Long updateUserId;
    private LocalDateTime updateTime;
}
