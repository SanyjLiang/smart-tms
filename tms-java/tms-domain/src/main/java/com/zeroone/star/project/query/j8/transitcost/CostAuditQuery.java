package com.zeroone.star.project.query.j8.transitcost;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：费用审核 查询条件
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 七洛1037
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "费用审核 查询条件")
public class CostAuditQuery extends PageQuery {

    @Schema(description = "车辆ID（按车牌选择车辆）", defaultValue = "1")
    private Long vehicleId;

    @Schema(description = "费用类型：10现金 20油费 30ETC 40尿素", defaultValue = "10")
    private Integer costType;

    @Schema(description = "审核状态：1待审核 2审核通过 3审核驳回", defaultValue = "1")
    private Integer auditStatus;

    @Schema(description = "上报日期范围-起（yyyy-MM-dd）", type = "string", format = "date", defaultValue = "2026-11-01")
    private String beginDate;

    @Schema(description = "上报日期范围-止（yyyy-MM-dd）", type = "string", format = "date", defaultValue = "2026-11-30")
    private String endDate;

    @Schema(description = "运单号（模糊，t_waybill.waybill_number）", defaultValue = "")
    private String waybillNumber;

    @Schema(description = "箱号（模糊，t_waybill.container_number）", defaultValue = "")
    private String boxNum;

    @Schema(description = "司机ID（t_car_cost_tabulation.driver_id）", defaultValue = "")
    private Long driverId;

    @Schema(description = "费用项ID（t_car_cost_tabulation.category_id）", defaultValue = "")
    private Long categoryId;
}
