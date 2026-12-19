package com.zeroone.star.project.query.j7.maintain;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：审车列表查询对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "审车查询对象")
public class ReviewQuery extends PageQuery {

    private static final long serialVersionUID = 1L;

    @Schema(description = "车辆ID", example = "1")
    private Long vehicleId;

    @Schema(description = "企业ID", example = "1")
    private Long enterpriseId;

    @Schema(description = "审车人（模糊匹配）", example = "张三")
    private String reviewPerson;

    @Schema(description = "审车地点（模糊匹配）", example = "XX车管所")
    private String reviewPlant;

    @Schema(description = "审车时间起", example = "2026-11-01 00:00:00")
    private LocalDateTime reviewDateStart;

    @Schema(description = "审车时间止", example = "2026-11-30 23:59:59")
    private LocalDateTime reviewDateEnd;
}
