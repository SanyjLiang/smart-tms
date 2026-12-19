package com.zeroone.star.sysmanager.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>描述：菜单表，对应 t_menu</p>
 *
 * @author xuegong
 * @version 1.0.0
 */
@Getter
@Setter
@ToString
@TableName("t_menu")
public class Menu implements Serializable {

    private static final long serialVersionUID = 1L;

    /** 菜单ID，由 MyBatis-Plus 生成。 */
    @TableId(value = "menu_id", type = IdType.ASSIGN_ID)
    private Long menuId;

    /** 菜单名称。 */
    private String menuName;

    /** 类型：1目录，2菜单，3功能点，4外链，沿用接口约定。 */
    private Integer menuType;

    /** 平台端标记：0租户端，1平台端。 */
    private Integer platformFlag;

    /** 父菜单ID，0表示顶级菜单。 */
    private Long parentId;

    /** 显示顺序。 */
    private Integer sort;

    /** 路由地址。 */
    private String path;

    /** 组件路径。 */
    private String component;

    /** 权限字符串。 */
    private String perms;

    /** 权限标识。 */
    private String permsIdentifier;

    /** 菜单图标。 */
    private String icon;

    /** 功能点关联菜单ID。 */
    private Long contextMenuId;

    /** 是否外链：0否，1是。 */
    private Integer frameFlag;

    /** 是否缓存：0否，1是。 */
    private Integer cacheFlag;

    /** 显示状态：0隐藏，1显示。 */
    private Integer visibleFlag;

    /** 禁用状态：0正常，1禁用。 */
    private Integer disabledFlag;

    /** 删除状态：0未删除，1已删除。 */
    @TableLogic(value = "0", delval = "1")
    private Integer deletedFlag;

    /** 创建人ID，由业务层根据当前登录用户赋值。 */
    private Long createUserId;

    /** 创建时间，复用现有自动填充器。 */
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    /** 修改人ID，由业务层根据当前登录用户赋值。 */
    private Long updateUserId;

    /** 菜单写入时由业务层记录时间；兼容现有修改填充器。 */
    @TableField(fill = FieldFill.UPDATE)
    private LocalDateTime updateTime;
}
