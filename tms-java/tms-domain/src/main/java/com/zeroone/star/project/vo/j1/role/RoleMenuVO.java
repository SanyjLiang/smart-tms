package com.zeroone.star.project.vo.j1.role;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.util.List;

@Data
@Schema(description = "角色菜单VO")
public class RoleMenuVO {
    @Schema(type = "string", description = "角色ID")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long roleId;

    @Schema(description = "菜单树列表")
    private List<RoleMenuTreeVO> menuTreeList;

    @Schema(description = "已选择的菜单ID")
    @JsonSerialize(contentUsing = ToStringSerializer.class)
    private List<Long> selectedMenuId;
}
