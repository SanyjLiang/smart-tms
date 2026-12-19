package com.zeroone.star.project.vo.j2.sm.mm;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>描述：菜单详情，用于查看详情与编辑表单回填</p>
 * @author 回到那时候
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "菜单-详情（表单回填）")
public class MenuDetailVO extends MenuVO {

    @Schema(description = "功能点关联菜单ID（仅功能点类型使用）", example = "101")
    private Long contextMenuId;
}