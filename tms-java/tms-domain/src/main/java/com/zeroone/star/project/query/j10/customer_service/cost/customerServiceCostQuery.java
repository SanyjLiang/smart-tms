package com.zeroone.star.project.query.j10.customer_service.cost;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.util.Date;

/**
 * <p>
 * 描述：客服成本查询类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j10组
 * @version 1.0.0
 */
@Schema(description = "客服成本查询类")
@Data
public class customerServiceCostQuery extends PageQuery {

    @Schema(description = "查询日期（年月日） 查询结果为整个月份的数据", example = "2026-11-01", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private Date date;

    @Schema(description = "员工ID", example = "1")
    private Long employeeId;

    /**
     * 排除的运单状态，仅后端内部使用，不对外暴露
     */
    @Schema(hidden = true)
    private Integer excludeWaybillStatus;


}
