package com.zeroone.star.project.dto.j2.sm.mm;

import io.swagger.v3.oas.annotations.media.Schema;
import com.fasterxml.jackson.databind.annotation.JsonDeserialize;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * <p>描述：新增菜单参数</p>
 * @author xuegong
 * @version 1.0.0
 */
@Data
@Schema(description = "菜单-新增参数")
public class MenuAddDTO {

    @Schema(description = "菜单名称", example = "菜单管理")
    @NotBlank(message = "菜单名称不能为空")
    @Size(max = 50, message = "菜单名称不能超过50个字符")
    private String menuName;

    @Schema(description = "类型：1目录 2菜单 3按钮 4外链", example = "2")
    @NotNull(message = "菜单类型必须传入")
    @Min(value = 1, message = "菜单类型只能为1至4")
    @Max(value = 4, message = "菜单类型只能为1至4")
    @JsonDeserialize(using = MenuNumberDeserializer.IntegerValue.class)
    private Integer menuType;

    @Schema(description = "平台端：0租户端 1平台端", example = "1")
    @NotNull(message = "平台端标记必须传入")
    @Min(value = 0, message = "平台端标记只能为0或1")
    @Max(value = 1, message = "平台端标记只能为0或1")
    @JsonDeserialize(using = MenuNumberDeserializer.IntegerValue.class)
    private Integer platformFlag;

    @Schema(description = "父菜单ID，0为顶级", example = "45")
    @NotNull(message = "父菜单ID必须传入，顶级菜单传0")
    @Min(value = 0, message = "父菜单ID不能小于0")
    @JsonDeserialize(using = MenuNumberDeserializer.LongValue.class)
    private Long parentId;

    @Schema(description = "显示顺序，数字越小越靠前", example = "1")
    @NotNull(message = "显示顺序必须传入")
    @JsonDeserialize(using = MenuNumberDeserializer.IntegerValue.class)
    private Integer sort;

    @Schema(description = "路由地址", example = "/system/menu")
    @Size(max = 255, message = "路由地址不能超过255个字符")
    private String path;

    @Schema(description = "组件路径", example = "system/menu/index")
    @Size(max = 255, message = "组件路径不能超过255个字符")
    private String component;

    @Schema(description = "权限字符串", example = "MenuController.queryMenuList")
    private String perms;

    @Schema(description = "权限标识", example = "system:menu:Query")
    private String permsIdentifier;

    @Schema(description = "菜单图标", example = "setting")
    @Size(max = 100, message = "菜单图标不能超过100个字符")
    private String icon;

    @Schema(description = "功能点关联菜单ID，仅功能点类型使用", example = "101")
    @JsonDeserialize(using = MenuNumberDeserializer.LongValue.class)
    private Long contextMenuId;

    @Schema(description = "是否外链：0否 1是", example = "0")
    @NotNull(message = "外链标记必须传入")
    @Min(value = 0, message = "外链标记只能为0或1")
    @Max(value = 1, message = "外链标记只能为0或1")
    @JsonDeserialize(using = MenuNumberDeserializer.IntegerValue.class)
    private Integer frameFlag;

    @Schema(description = "是否缓存：0否 1是", example = "1")
    @NotNull(message = "缓存标记必须传入")
    @Min(value = 0, message = "缓存标记只能为0或1")
    @Max(value = 1, message = "缓存标记只能为0或1")
    @JsonDeserialize(using = MenuNumberDeserializer.IntegerValue.class)
    private Integer cacheFlag;

    @Schema(description = "显示状态：0隐藏 1显示", example = "1")
    @NotNull(message = "显示状态必须传入")
    @Min(value = 0, message = "显示状态只能为0或1")
    @Max(value = 1, message = "显示状态只能为0或1")
    @JsonDeserialize(using = MenuNumberDeserializer.IntegerValue.class)
    private Integer visibleFlag;

    @Schema(description = "禁用状态：0正常 1禁用", example = "0")
    @NotNull(message = "禁用状态必须传入")
    @Min(value = 0, message = "禁用状态只能为0或1")
    @Max(value = 1, message = "禁用状态只能为0或1")
    @JsonDeserialize(using = MenuNumberDeserializer.IntegerValue.class)
    private Integer disabledFlag;

    /** 先去除首尾空白，再按实际名称校验长度。 */
    public void setMenuName(String menuName) {
        this.menuName = menuName == null ? null : menuName.trim();
    }
}
