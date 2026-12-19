package com.zeroone.star.project.dto.j2.sm.mm;

import com.fasterxml.jackson.annotation.JsonAnySetter;
import com.fasterxml.jackson.annotation.JsonIgnore;
import com.fasterxml.jackson.databind.annotation.JsonDeserialize;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import lombok.AccessLevel;
import lombok.Data;
import lombok.Getter;
import lombok.Setter;

import java.util.Collections;
import java.util.LinkedHashSet;
import java.util.Set;

/**
 * <p>描述：菜单局部修改参数，与新增的必传规则独立</p>
 * @author xuegong
 * @version 1.0.0
 */
@Data
@Schema(description = "菜单局部修改：menuId必传；其余字段省略时不修改，明确传null仅允许清空可空字段")
public class MenuModifyDTO {

    @Schema(description = "待修改的菜单ID", example = "100")
    @NotNull(message = "待修改的菜单ID必须传入")
    @Positive(message = "待修改的菜单ID必须大于0")
    @JsonDeserialize(using = MenuNumberDeserializer.LongValue.class)
    private Long menuId;

    @Schema(description = "菜单名称", example = "菜单管理")
    private String menuName;

    @Schema(description = "类型：1目录 2菜单 3按钮 4外链", example = "2")
    @JsonDeserialize(using = MenuNumberDeserializer.IntegerValue.class)
    private Integer menuType;

    @Schema(description = "平台端：0租户端 1平台端", example = "1")
    @JsonDeserialize(using = MenuNumberDeserializer.IntegerValue.class)
    private Integer platformFlag;

    @Schema(description = "父菜单ID，0为顶级", example = "45")
    @JsonDeserialize(using = MenuNumberDeserializer.LongValue.class)
    private Long parentId;

    @Schema(description = "显示顺序，数字越小越靠前", example = "1")
    @JsonDeserialize(using = MenuNumberDeserializer.IntegerValue.class)
    private Integer sort;

    @Schema(description = "路由地址", example = "/system/menu")
    private String path;

    @Schema(description = "组件路径", example = "system/menu/index")
    private String component;

    @Schema(description = "权限字符串", example = "MenuController.queryMenuList")
    private String perms;

    @Schema(description = "权限标识", example = "system:menu:Query")
    private String permsIdentifier;

    @Schema(description = "菜单图标", example = "setting")
    private String icon;

    @Schema(description = "功能点关联菜单ID", example = "101")
    @JsonDeserialize(using = MenuNumberDeserializer.LongValue.class)
    private Long contextMenuId;

    @Schema(description = "是否外链：0否 1是", example = "0")
    @JsonDeserialize(using = MenuNumberDeserializer.IntegerValue.class)
    private Integer frameFlag;

    @Schema(description = "是否缓存：0否 1是", example = "1")
    @JsonDeserialize(using = MenuNumberDeserializer.IntegerValue.class)
    private Integer cacheFlag;

    @Schema(description = "显示状态：0隐藏 1显示", example = "1")
    @JsonDeserialize(using = MenuNumberDeserializer.IntegerValue.class)
    private Integer visibleFlag;

    @Schema(description = "禁用状态：0正常 1禁用", example = "0")
    @JsonDeserialize(using = MenuNumberDeserializer.IntegerValue.class)
    private Integer disabledFlag;

    @JsonIgnore
    @Schema(hidden = true)
    @Getter(AccessLevel.NONE)
    @Setter(AccessLevel.NONE)
    private final Set<String> suppliedFields = new LinkedHashSet<>();

    /** 返回实际出现在请求中的可编辑字段，包括明确传 null 的字段。 */
    @JsonIgnore
    public Set<String> suppliedFields() {
        return Collections.unmodifiableSet(suppliedFields);
    }

    @JsonAnySetter
    public void rejectUnknownField(String name, Object value) {
        throw new IllegalArgumentException("不支持的菜单修改字段：" + name);
    }

    public void setMenuName(String menuName) {
        suppliedFields.add("menuName");
        this.menuName = menuName;
    }

    public void setMenuType(Integer menuType) {
        suppliedFields.add("menuType");
        this.menuType = menuType;
    }

    public void setPlatformFlag(Integer platformFlag) {
        suppliedFields.add("platformFlag");
        this.platformFlag = platformFlag;
    }

    public void setParentId(Long parentId) {
        suppliedFields.add("parentId");
        this.parentId = parentId;
    }

    public void setSort(Integer sort) {
        suppliedFields.add("sort");
        this.sort = sort;
    }

    public void setPath(String path) {
        suppliedFields.add("path");
        this.path = path;
    }

    public void setComponent(String component) {
        suppliedFields.add("component");
        this.component = component;
    }

    public void setPerms(String perms) {
        suppliedFields.add("perms");
        this.perms = perms;
    }

    public void setPermsIdentifier(String permsIdentifier) {
        suppliedFields.add("permsIdentifier");
        this.permsIdentifier = permsIdentifier;
    }

    public void setIcon(String icon) {
        suppliedFields.add("icon");
        this.icon = icon;
    }

    public void setContextMenuId(Long contextMenuId) {
        suppliedFields.add("contextMenuId");
        this.contextMenuId = contextMenuId;
    }

    public void setFrameFlag(Integer frameFlag) {
        suppliedFields.add("frameFlag");
        this.frameFlag = frameFlag;
    }

    public void setCacheFlag(Integer cacheFlag) {
        suppliedFields.add("cacheFlag");
        this.cacheFlag = cacheFlag;
    }

    public void setVisibleFlag(Integer visibleFlag) {
        suppliedFields.add("visibleFlag");
        this.visibleFlag = visibleFlag;
    }

    public void setDisabledFlag(Integer disabledFlag) {
        suppliedFields.add("disabledFlag");
        this.disabledFlag = disabledFlag;
    }

}
