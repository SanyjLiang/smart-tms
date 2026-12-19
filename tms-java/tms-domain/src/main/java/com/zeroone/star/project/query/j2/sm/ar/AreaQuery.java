package com.zeroone.star.project.query.j2.sm.ar;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * 地区列表查询条件。
 *
 * <p>
 * 分页参数 pageNum 和 pageSize 从 PageQuery 继承。
 * </p>
 *
 * @author aliaosha
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "地区列表查询条件")
public class AreaQuery extends PageQuery {

    /**
     * 父级地区编码，0 表示查询顶级地区。
     */
    @NotNull(message = "父级地区编码不能为空")
    @Min(value = 0, message = "父级地区编码不能小于0")
    @Schema(
            description = "父级地区编码，顶级地区传0",
            example = "110100",
            requiredMode = Schema.RequiredMode.REQUIRED
    )
    private Long parentCode;

    /**
     * 地区名称，支持模糊查询。
     */
    @Schema(description = "地区名称，模糊查询", example = "东城")
    private String areaName;
}