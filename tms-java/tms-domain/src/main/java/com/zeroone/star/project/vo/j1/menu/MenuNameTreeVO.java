package com.zeroone.star.project.vo.j1.menu;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;

import com.zeroone.star.project.utils.tree.TreeNode;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.util.List;

/**
 * <p>
 * 描述：获取菜单名称树
 * </p>
 * @author eliauk
 */
@Data
public class MenuNameTreeVO extends TreeNode {
    @Schema(type = "string", description = "菜单 ID", example = "26", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonSerialize(using = ToStringSerializer.class)
    private Long menuId;
    @Schema(description = "菜单名称", example = "菜单管理", maxLength = 200,
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String menuName;
    @Schema(description = "菜单类型（1 目录，2 菜单，3 功能点）", example = "2",
            allowableValues = {"1", "2", "3"}, requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer menuType;
    @Schema(description = "子菜单")
    public List<MenuNameTreeVO> getChildren(){
        return childrenElementTrans();
    }
}
