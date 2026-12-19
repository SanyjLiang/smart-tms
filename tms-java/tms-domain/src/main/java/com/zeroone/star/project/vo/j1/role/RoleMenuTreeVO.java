package com.zeroone.star.project.vo.j1.role;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import java.util.List;

@Data
@Schema(description = "角色菜单树节点VO")
public class RoleMenuTreeVO {

    @Schema(type = "string", description = "菜单ID", example = "177")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long menuId;

    @Schema(description = "菜单名称", example = "通知消息")
    private String menuName;

    @Schema(type = "string", description = "上下文菜单ID", example = "null")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long contextMenuId;

    @Schema(type = "string", description = "父菜单ID", example = "0")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long parentId;

    @Schema(description = "菜单类型：1目录 2页面 3按钮", example = "1")
    private Integer menuType;

    @Schema(description = "子菜单列表")
    private List<RoleMenuTreeVO> children;
}
