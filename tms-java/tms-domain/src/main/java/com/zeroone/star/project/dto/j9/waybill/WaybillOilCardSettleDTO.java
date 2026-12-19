package com.zeroone.star.project.dto.j9.waybill;

import com.fasterxml.jackson.databind.annotation.JsonDeserialize;
import com.zeroone.star.project.support.j9.waybill.StrictLongDeserializer;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.io.Serializable;

/**
 * <p>
 * 运单油卡结算申请参数
 * 对应油卡充值申请表单
 * </p>
 *
 * @since 2026-11-28
 */
@Data
@Schema(description = "运单油卡结算申请参数")
public class WaybillOilCardSettleDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 运单ID
     */
    @NotNull(message = "运单ID不能为空")
    @Positive(message = "运单ID必须大于0")
    @JsonDeserialize(using = StrictLongDeserializer.class)
    @Schema(description = "运单ID", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long waybillId;

    /**
     * 油卡副卡ID
     */
    @NotNull(message = "油卡ID不能为空")
    @Positive(message = "油卡ID必须大于0")
    @JsonDeserialize(using = StrictLongDeserializer.class)
    @Schema(description = "油卡副卡ID", example = "7001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long oilCardId;

    /**
     * 申请备注
     */
    @Size(max = 2000, message = "备注长度不能超过2000")
    @Schema(description = "申请备注", example = "油卡充值申请")
    private String remark;
}
