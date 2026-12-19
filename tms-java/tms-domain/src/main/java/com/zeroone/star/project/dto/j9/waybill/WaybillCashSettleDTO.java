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
 * 运单现金结算申请参数
 * 对应提交应付结算表单
 * </p>
 *
 * @since 2026-11-28
 */
@Data
@Schema(description = "运单现金结算申请参数")
public class WaybillCashSettleDTO implements Serializable {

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
     * 司机或车队的收款银行卡ID
     */
    @NotNull(message = "银行卡ID不能为空")
    @Positive(message = "银行卡ID必须大于0")
    @JsonDeserialize(using = StrictLongDeserializer.class)
    @Schema(description = "收款银行卡ID", example = "9001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long bankId;

    /**
     * 申请备注
     */
    @Size(max = 2000, message = "备注长度不能超过2000")
    @Schema(description = "申请备注", example = "现金费用结算申请")
    private String remark;
}
