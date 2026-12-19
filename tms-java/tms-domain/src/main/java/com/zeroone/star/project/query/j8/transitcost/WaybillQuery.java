package com.zeroone.star.project.query.j8.transitcost;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：提交核算页-运单列表查询条件
 * </p>
 * <p>字段与页面筛选控件对应，服务端统一按当前登录企业隔离。</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "运单列表查询条件")
public class WaybillQuery extends PageQuery {

    @Schema(description = "运单号（模糊）", defaultValue = "")
    private String waybillNumber;

    @Schema(description = "箱号（模糊，t_waybill.container_number）", defaultValue = "")
    private String containerNumber;

    @Schema(description = "货主ID", defaultValue = "")
    private Long shipperId;

    @Schema(description = "货主名称（模糊，t_shipper.consignor / short_name）", defaultValue = "")
    private String shipperName;

    @Schema(description = "司机ID", defaultValue = "")
    private Long driverId;

    @Schema(description = "司机姓名（模糊，t_employee.actual_name）", defaultValue = "")
    private String driverName;

    @Schema(description = "车辆ID", defaultValue = "")
    private Long vehicleId;

    @Schema(description = "车牌号（模糊，t_vehicle.vehicle_number）", defaultValue = "")
    private String vehicleNumber;

    @Schema(description = "运单状态（t_waybill.waybill_status）", defaultValue = "")
    private Integer waybillStatus;

    @Schema(description = "审核状态（t_waybill.audit_status）", defaultValue = "")
    private Integer auditStatus;

    @Schema(description = "提交核算状态：0-未提交 1-已提交", defaultValue = "")
    private Integer submitReceiveFlag;

    @Schema(description = "业务日期起始（yyyy-MM-dd）", type = "string", format = "date", defaultValue = "")
    private String businessDateStart;

    @Schema(description = "业务日期截止（yyyy-MM-dd）", type = "string", format = "date", defaultValue = "")
    private String businessDateEnd;

    @Schema(description = "关键字（模糊匹配 运单号 / 箱号 / 车牌号）", defaultValue = "")
    private String keywords;
}
