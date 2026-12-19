package com.zeroone.star.project.vo.j2.sm.mm;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>描述：菜单列表数据</p>
 * @author 回到那时候
 * @version 1.0.0
 */
@Data
@Schema(description = "菜单-列表行")
public class MenuVO {

    @Schema(description = "菜单ID", example = "100")
    private Long menuId;

    @Schema(description = "父菜单ID，0为顶级", example = "0")
    private Long parentId;

    @Schema(description = "菜单名称", example = "系统管理")
    private String menuName;

    @Schema(description = "类型：1目录 2菜单 3功能点 4外链", example = "1")
    private Integer menuType;

    @Schema(description = "图标", example = "setting")
    private String icon;

    @Schema(description = "路由地址", example = "/system")
    private String path;

    @Schema(description = "组件路径", example = "system/menu/index")
    private String component;

    @Schema(description = "后端权限", example = "MenuController.queryMenu")
    private String perms;

    @Schema(description = "前端权限字符", example = "system:menu:Query")
    private String permsIdentifier;

    @Schema(description = "平台端：0租户端 1平台端", example = "1")
    private Integer platformFlag;

    @Schema(description = "是否外链：0否 1是", example = "0")
    private Integer frameFlag;

    @Schema(description = "是否缓存：0否 1是", example = "1")
    private Integer cacheFlag;

    @Schema(description = "禁用状态：0正常 1禁用", example = "0")
    private Integer disabledFlag;

    @Schema(description = "显示状态：0隐藏 1显示", example = "1")
    private Integer visibleFlag;

    @Schema(description = "显示顺序", example = "1")
    private Integer sort;
}