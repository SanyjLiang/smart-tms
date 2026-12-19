package com.zeroone.star.project.dto.j1.menu;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.*;
import lombok.Data;

/**
 * <p>
 * 描述：新增菜单
 * </p>
 * @author eliauk
 */
@Data
@Schema(description = "新增菜单请求")
public class MenuAddDTO {

    @Schema(description = "菜单名称", example = "菜单管理", maxLength = 200,
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank
    @Size(max = 200)
    private String menuName;

    @Schema(description = "菜单类型（1 目录，2 菜单，3 功能点）", example = "2",
            allowableValues = {"1", "2", "3"}, requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull
    @Min(1)
    @Max(3)
    private Integer menuType;

    @Schema(description = "父菜单 ID，顶级菜单填 0", example = "45",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull
    @Min(0)
    private Long parentId;

    @Schema(description = "是否为平台端菜单（0 否，1 是）", example = "1", defaultValue = "0")
    @Min(0)
    @Max(1)
    private Integer platformFlag;

    @Schema(description = "显示顺序", example = "0")
    private Integer sort;

    @Size(max = 255)
    @Schema(description = "路由地址", example = "/menu/list", maxLength = 255)
    private String path;

    @Size(max = 255)
    @Schema(description = "组件路径", example = "/system/menu/menu-list.vue", maxLength = 255)
    private String component;

    @Size(max = 100)
    @Schema(description = "菜单图标", example = "CopyOutlined", maxLength = 100)
    private String icon;

    @Schema(description = "接口权限字符串", example = "MenuController.queryMenuList")
    private String perms;

    @Schema(description = "权限标识", example = "system:menu:Query")
    private String permsIdentifier;

    @Schema(description = "功能点关联的菜单 ID", example = "76")
    private Long contextMenuId;

    @Schema(description = "是否为外链（0 否，1 是）", example = "0", defaultValue = "0")
    @Min(0)
    @Max(1)
    private Integer frameFlag;

    @Schema(description = "是否缓存（0 否，1 是）", example = "0", defaultValue = "0")
    @Min(0)
    @Max(1)
    private Integer cacheFlag;

    @Schema(description = "显示状态（0 隐藏，1 显示）", example = "1", defaultValue = "1")
    @Min(0)
    @Max(1)
    private Integer visibleFlag;

    @Schema(description = "禁用状态（0 正常，1 禁用）", example = "0", defaultValue = "0")
    @Min(0)
    @Max(1)
    private Integer disabledFlag;
}
