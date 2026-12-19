package com.zeroone.star.project.query.j1.menu;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：获取菜单列表(条件+分页)
 * </p>
 * @author eliauk
 */
@Data
public class MenuQuery extends PageQuery{
    @Schema(description = "菜单名称", example = "菜单管理", maxLength = 200,
            requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String menuName;
    @Schema(description = "菜单类型（1 目录，2 菜单，3 功能点），省略时不限类型", example = "2",
            allowableValues = {"1", "2", "3"}, requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private Integer menuType;
    @Schema(description = "是否为平台端菜单（0 否，1 是），省略时不限平台端", example = "0",
            allowableValues = {"0", "1"}, requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private Integer platformFlag;
    @Schema(description = "显示状态（0 隐藏，1 显示），省略时不限显示状态", example = "0",
            allowableValues = {"0", "1"}, requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private Integer visibleFlag;
}
