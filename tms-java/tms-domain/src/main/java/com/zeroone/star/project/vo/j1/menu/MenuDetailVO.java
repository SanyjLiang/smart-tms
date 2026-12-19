package com.zeroone.star.project.vo.j1.menu;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 获取指定菜单详情
 * </p>
 * @author eliauk
 */
@Data
public class MenuDetailVO {
    // 菜单和父菜单
    @Schema(type = "string", description = "菜单 ID", example = "26", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonSerialize(using = ToStringSerializer.class)
    private Long menuId;
    @Schema(description = "父菜单 ID，顶级菜单为 0", example = "45",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonSerialize(using = ToStringSerializer.class)
    private Long parentId;
    @Schema(description = "菜单名称", example = "菜单管理", maxLength = 200,
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String menuName;
    @Schema(description = "菜单类型（1 目录，2 菜单，3 功能点）", example = "2",
            allowableValues = {"1", "2", "3"}, requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer menuType;

    // 页面配置
    @Schema(description = "路由地址", example = "/menu/list", maxLength = 255)
    private String path;
    @Schema(description = "组件路径", example = "/system/menu/menu-list.vue", maxLength = 255)
    private String component;
    @Schema(description = "菜单图标", example = "CopyOutlined", maxLength = 100)
    private String icon;
    @Schema(description = "显示顺序", example = "1")
    private Integer sort;

    // 状态和开关
    @Schema(description = "是否为平台端菜单（0 否，1 是）", example = "1",
            allowableValues = {"0", "1"}, requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer platformFlag;
    @Schema(description = "显示状态（0 隐藏，1 显示）", example = "1",
            allowableValues = {"0", "1"}, requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer visibleFlag;
    @Schema(description = "禁用状态（0 正常，1 禁用）", example = "0",
            allowableValues = {"0", "1"}, requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer disabledFlag;
    @Schema(description = "是否为外链（0 否，1 是）", example = "0",
            allowableValues = {"0", "1"}, requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer frameFlag;
    @Schema(description = "是否缓存（0 否，1 是）", example = "0",
            allowableValues = {"0", "1"}, requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer cacheFlag;

    // 权限配置
    @Schema(description = "权限字符串", example = "MenuController.queryMenuList")
    private String perms;
    @Schema(description = "权限字符串", example = "system:department:Add")
    private String permsIdentifier;
    @Schema(type = "string", description = "功能点关联菜单ID", example = "76")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long contextMenuId;
}
