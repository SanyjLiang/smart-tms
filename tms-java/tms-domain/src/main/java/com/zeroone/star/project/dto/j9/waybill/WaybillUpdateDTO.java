package com.zeroone.star.project.dto.j9.waybill;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDate;
import java.time.LocalDateTime;

/**
 * <p>
 * 修改运单参数
 * 对应参考前端 waybill-update-modal.vue
 * </p>
 *
 * @author mie
 * @since 2026-11-21
 */
@Data
@Schema(description = "修改运单参数")
public class WaybillUpdateDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 运单ID
     */
    @NotNull(message = "运单ID不能为空")
    @Schema(description = "运单ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long waybillId;

    /**
     * 结算方式：10-到付，20-月结
     */
    @NotNull(message = "结算方式不能为空")
    @Schema(description = "结算方式：10-到付，20-月结", example = "20", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer settleMode;

    /**
     * 结算类型：10-司机，20-车队
     */
    @Schema(description = "结算类型：10-司机，20-车队", example = "20")
    private Integer settleType;

    /**
     * 运输方式：10-长途，20-短驳内部，30-短驳外部
     */
    @NotNull(message = "运输方式不能为空")
    @Schema(description = "运输方式：10-长途，20-短驳内部，30-短驳外部", example = "10",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer transportMode;

    /**
     * 车队ID，结算类型为车队时传
     */
    @Schema(description = "车队ID，结算类型为车队时传", example = "3001")
    private Long fleetId;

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
     * 备注
     */
    @Schema(description = "备注", example = "修改备注")
    private String remark;
}
