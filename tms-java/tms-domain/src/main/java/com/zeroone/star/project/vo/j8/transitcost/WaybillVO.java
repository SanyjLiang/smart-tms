package com.zeroone.star.project.vo.j8.transitcost;

import com.fasterxml.jackson.annotation.JsonInclude;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：提交核算页-运单列表行
 * </p>
 * <p>字段取自 t_waybill 及关联表（货主/车辆/司机），共 34 列，与页面表头一一对应。</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@Data
@JsonInclude(JsonInclude.Include.ALWAYS)
@Schema(description = "运单列表行")
public class WaybillVO {

    @Schema(description = "运单ID", example = "1")
    private Long waybillId;

    @Schema(description = "运单号", example = "TYD202612010001")
    private String waybillNumber;

    @Schema(description = "箱号", example = "TCLU1234567")
    private String containerNumber;

    @Schema(description = "货主ID", example = "1")
    private Long shipperId;

    @Schema(description = "货主名称", example = "某某物流")
    private String shipperName;

    @Schema(description = "货主简称", example = "某某")
    private String shipperShortName;

    @Schema(description = "车辆ID", example = "1")
    private Long vehicleId;

    @Schema(description = "车牌号", example = "湘A12345")
    private String vehicleNumber;

    @Schema(description = "车型", example = "重型半挂牵引车")
    private String vehicleType;

    @Schema(description = "司机ID", example = "10")
    private Long driverId;

    @Schema(description = "司机姓名", example = "张三")
    private String driverName;

    @Schema(description = "车队ID", example = "1")
    private Long fleetId;

    @Schema(description = "订单ID", example = "8801")
    private Long orderId;

    @Schema(description = "订单类型", example = "1")
    private Integer orderType;

    @Schema(description = "运单状态", example = "30")
    private Integer waybillStatus;

    @Schema(description = "审核状态", example = "2")
    private Integer auditStatus;

    @Schema(description = "结算方式", example = "1")
    private Integer settleType;

    @Schema(description = "结算模式", example = "1")
    private Integer settleMode;

    @Schema(description = "是否已提交核算：0-未提交 1-已提交", example = "0")
    private Integer submitReceiveFlag;

    @Schema(description = "应收运费", example = "10000.0000")
    private BigDecimal receiveAmount;

    @Schema(description = "应付金额", example = "8000.0000")
    private BigDecimal payableAmount;

    @Schema(description = "工资合计", example = "3000.0000")
    private BigDecimal salaryAmount;

    @Schema(description = "车辆成本", example = "2000.0000")
    private BigDecimal carCostAmount;

    @Schema(description = "已付金额", example = "0.0000")
    private BigDecimal paidAmount;

    @Schema(description = "利润", example = "2000.0000")
    private BigDecimal profitAmount;

    @Schema(description = "应付现金", example = "1000.0000")
    private BigDecimal payableCashAmount;

    @Schema(description = "应付油卡", example = "1000.0000")
    private BigDecimal payableOilCardAmount;

    @Schema(description = "支付状态", example = "0")
    private Integer payStatus;

    @Schema(description = "现金支付状态", example = "0")
    private Integer cashPayStatus;

    @Schema(description = "油卡支付状态", example = "0")
    private Integer oilCardPayStatus;

    @Schema(description = "税点", example = "0.09")
    private BigDecimal taxPoint;

    @Schema(description = "路线", example = "深圳-广州")
    private String routeName;

    @Schema(description = "距离（公里）", example = "150.00")
    private BigDecimal distance;

    @Schema(description = "业务日期", example = "2026-11-18")
    private String businessDate;

    @Schema(description = "装货时间", example = "2026-11-18 09:00:00")
    private String loadTime;

    @Schema(description = "卸货时间", example = "2026-11-18 18:00:00")
    private String unloadTime;

    @Schema(description = "完成时间", example = "2026-11-18 19:00:00")
    private String completeTime;

    @Schema(description = "备注")
    private String remark;

    @Schema(description = "创建人")
    private String createUserName;

    @Schema(description = "创建时间", example = "2026-11-18 08:00:00")
    private String createTime;
}
