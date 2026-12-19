package com.zeroone.star.project.dto.j9.waybill;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>
 * 新增运单参数
 * 对应参考前端订单分配司机表单 schedule-modal.vue
 * </p>
 *
 * @author mie
 * @since 2026-11-21
 */
@Data
@Schema(description = "新增运单参数")
public class WaybillAddDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 订单ID
     */
    @NotNull(message = "订单ID不能为空")
    @Schema(description = "订单ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long orderId;

    /**
     * 收款金额
     */
    @NotNull(message = "收款金额不能为空")
    @Schema(description = "收款金额", example = "1200.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal receiveAmount;

    /**
     * 现金运费
     */
    @NotNull(message = "现金不能为空")
    @Schema(description = "现金运费", example = "700.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal cashAmount;

    /**
     * 油卡费用
     */
    @NotNull(message = "油卡费用不能为空")
    @Schema(description = "油卡费用", example = "300.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal oilCardAmount;

    /**
     * 分配货物列表
     */
    @NotEmpty(message = "货物信息不能为空")
    @Valid
    @Schema(description = "分配货物列表", requiredMode = Schema.RequiredMode.REQUIRED)
    private List<WaybillGoodsDTO> goodsFormList;

    /**
     * 分段运输信息，订单为分段运输时传
     */
    @Valid
    @Schema(description = "分段运输信息，订单为分段运输时传")
    private WaybillSplitTransportDTO splitTransportForm;

    /**
     * 运输方式：10-长途，20-短驳内部，30-短驳外部
     */
    @NotNull(message = "运输方式不能为空")
    @Schema(description = "运输方式：10-长途，20-短驳内部，30-短驳外部", example = "10",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer transportMode;

    /**
     * 业务日期（账单月份）
     */
    @NotNull(message = "业务日期不能为空")
    @JsonFormat(pattern = "yyyy-MM-dd")
    @Schema(description = "业务日期（账单月份）", example = "2026-11-01", requiredMode = Schema.RequiredMode.REQUIRED)
    private LocalDate businessDate;

    /**
     * 装货时间
     */
    @NotNull(message = "装货时间不能为空")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @Schema(description = "装货时间", example = "2026-11-21 09:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    private LocalDateTime loadTime;

    /**
     * 卸货时间
     */
    @NotNull(message = "卸货时间不能为空")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @Schema(description = "卸货时间", example = "2026-11-21 18:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    private LocalDateTime unloadTime;

    /**
     * 结算方式：10-到付，20-月结
     */
    @NotNull(message = "结算方式不能为空")
    @Schema(description = "结算方式：10-到付，20-月结", example = "10", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer settleMode;

    /**
     * 司机ID
     */
    @NotNull(message = "司机不能为空")
    @Schema(description = "司机ID", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long driverId;

    /**
     * 车辆ID
     */
    @NotNull(message = "车辆不能为空")
    @Schema(description = "车辆ID", example = "2001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long vehicleId;

    /**
     * 车队ID，结算类型为车队时传
     */
    @Schema(description = "车队ID，结算类型为车队时传", example = "3001")
    private Long fleetId;

    /**
     * 备注
     */
    @Schema(description = "备注", example = "请按时装货")
    private String remark;
}
