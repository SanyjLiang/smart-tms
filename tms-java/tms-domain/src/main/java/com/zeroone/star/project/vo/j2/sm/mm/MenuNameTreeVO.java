package com.zeroone.star.project.vo.j2.sm.mm;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.util.List;

/**
 * <p>描述：菜单名称树节点，供父菜单下拉与角色权限分配共用</p>
 * @author 回到那时候
 * @version 1.0.0
 */
@Data
@Schema(description = "菜单-名称树节点")
public class MenuNameTreeVO {

    @Schema(description = "菜单ID（唯一标识）", example = "100")
    private Long menuId;

    @Schema(description = "菜单名称", example = "系统管理")
    private String menuName;

    @Schema(description = "类型：1目录 2菜单 3功能点 4外链", example = "1")
    private Integer menuType;

    @Schema(description = "子节点，叶子节点为 null")
    private List<MenuNameTreeVO> children;
}