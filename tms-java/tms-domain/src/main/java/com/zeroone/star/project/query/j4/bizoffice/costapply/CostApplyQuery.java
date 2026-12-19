package com.zeroone.star.project.query.j4.bizoffice.costapply;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;
import java.util.Date;

/**
 * <p>
 * 费用申请查询类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author MaxEliott
 * @Version 1.0.0
 */

@Data
@Schema(description = "费用申请查询类")
public class CostApplyQuery extends PageQuery {
    @Schema(description = "关键字（申请编号/applyNo）", example = "SQ20261119001")
    private String keywords;

    @Schema(description = "申请时间-开始", example = "2026-11-01")
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private Date applyDateStart;

    @Schema(description = "申请时间-结束", example = "2026-11-20")
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private Date applyDateEnd;

    @Schema(description = "部门名称", example = "客服")
    private String departmentName;
}
