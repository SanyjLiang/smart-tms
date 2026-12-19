package com.zeroone.star.project.dto.j5.ap.ayou;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.util.Date;


@Data
@Schema(description = "充值油卡DTO")
public class OilCardRechargeDTO {
    @Schema(description = "付款单ID", example = "10001", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "付款单ID不能为空")
    private Long payOrderId;

    @Schema(description = "充值时间", example = "2026-11-21 10:30:00", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "充值时间不能为空")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    private Date rechargeTime;

    @Schema(description = "充值凭证附件", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotEmpty(message = "充值凭证不能为空")
    private String attachment;
}
