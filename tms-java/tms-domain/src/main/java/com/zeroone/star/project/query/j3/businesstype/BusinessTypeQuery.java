package com.zeroone.star.project.query.j3.businesstype;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;

/**
 * <p>
 * 描述：BusinessType查询对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "BusinessType查询对象")
public class BusinessTypeQuery extends PageQuery {

    @Schema(description = "关键字（名称/编号/创建人，模糊匹配）", example = "海运")
    private String keyword;

    @Schema(description = "创建时间起（yyyy-MM-dd）", example = "2026-03-28")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate createTimeBegin;

    @Schema(description = "创建时间止（yyyy-MM-dd）", example = "2026-03-30")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate createTimeEnd;

    @Schema(description = "禁用状态（0启用 1禁用，不传为全部）", example = "0", allowableValues = {"0", "1"})
    private Integer disabledFlag;

    @Schema(description = "运输类型筛选（1去程 2回程 3短驳）", example = "1", allowableValues = {"1", "2", "3"})
    private Integer tripType;
}
