package com.zeroone.star.project.dto.j9.order;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.DecimalMin;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>描述：订单分配司机入参（生成运单）</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author jager
 * @version 1.0.0
 */
@Data
@Schema(description = "订单分配司机入参")
public class OrderAssignDriverDTO {

    @Schema(description = "订单ID", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "订单ID不能为空")
    private Long orderId;

    @Schema(description = "司机ID", example = "4001", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "司机ID不能为空")
    private Long driverId;

    @Schema(description = "车辆ID", example = "5001", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "车辆ID不能为空")
    private Long vehicleId;

    @Schema(description = "车队ID", example = "6001")
    private Long fleetId;

    @Schema(description = "运输路线ID", example = "7001")
    private Long transportRouteId;

    @Schema(description = "箱号", example = "TCLU1234567")
    private String containerNumber;

    @Schema(description = "铅封号", example = "SEAL0001")
    private String leadSealNumber;

    @Schema(description = "应收金额", example = "5000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "应收金额不能为空")
    @DecimalMin(value = "0", message = "应收金额不能为负数")
    private BigDecimal receiveAmount;

    @Schema(description = "应付现金金额", example = "3000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "应付现金金额不能为空")
    @DecimalMin(value = "0", message = "应付现金金额不能为负数")
    private BigDecimal cashAmount;

    @Schema(description = "应付油卡金额", example = "1200.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "应付油卡金额不能为空")
    @DecimalMin(value = "0", message = "应付油卡金额不能为负数")
    private BigDecimal oilCardAmount;

    @Schema(description = "结算方式(10-到付 20-月结)", example = "10", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "结算方式不能为空")
    private Integer settleMode;

    @Schema(description = "运输方式(10-长途 20-短驳内部 30-短驳外部)", example = "10", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "运输方式不能为空")
    private Integer transportMode;

    @Schema(description = "业务日期", example = "2026-11-22", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "业务日期不能为空")
    private LocalDate businessDate;

    @Schema(description = "装货时间", example = "2026-11-22T08:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "装货时间不能为空")
    private LocalDateTime loadTime;

    @Schema(description = "卸货时间", example = "2026-11-22T18:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "卸货时间不能为空")
    private LocalDateTime unloadTime;

    @Schema(description = "备注", example = "优先走高速")
    private String remark;

    @Schema(description = "分配货物列表", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotEmpty(message = "货物信息不能为空")
    @Valid
    private List<OrderGoodsFormDTO> goodsFormList;
}
