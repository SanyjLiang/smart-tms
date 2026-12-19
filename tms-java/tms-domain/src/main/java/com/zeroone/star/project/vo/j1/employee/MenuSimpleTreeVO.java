package com.zeroone.star.project.vo.j1.employee;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.util.List;

/**
 * <p>
 * 描述：菜单树节点
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@Data
@Schema(description = "菜单树节点")
public class MenuSimpleTreeVO implements Serializable {

    @Schema(type = "string", description = "菜单ID", example = "128")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long menuId;

    @Schema(description = "菜单名称", example = "员工管理")
    private String menuName;

    @Schema(type = "string", description = "功能点关联菜单ID", example = "46")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long contextMenuId;

    @Schema(type = "string", description = "父级菜单ID", example = "0")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long parentId;

    @Schema(description = "菜单类型", example = "2")
    private Integer menuType;

    @Schema(description = "子菜单列表")
    private List<MenuSimpleTreeVO> children;
}
