package com.zeroone.star.project.query.j2.sm.mm;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>描述：菜单查询条件</p>
 * @author 回到那时候
 * @version 1.0.0
 */
@Data
@Schema(description = "菜单-查询条件")
public class MenuQuery extends PageQuery {

    @Schema(description = "关键字，模糊匹配菜单名称/路由地址/组件路径/权限字符串", example = "菜单")
    private String keyword;

    @Schema(description = "类型：1目录 2菜单 3功能点 4外链", example = "2")
    private Integer menuType;

    @Schema(description = "平台端：0租户端 1平台端", example = "1")
    private Integer platformFlag;

    @Schema(description = "禁用状态：0正常 1禁用", example = "0")
    private Integer disabledFlag;

    @Schema(description = "是否外链：0否 1是", example = "0")
    private Integer frameFlag;

    @Schema(description = "是否缓存：0否 1是", example = "1")
    private Integer cacheFlag;

    @Schema(description = "显示状态：0隐藏 1显示", example = "1")
    private Integer visibleFlag;
}