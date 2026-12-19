package com.zeroone.star.project.dto.j9.waybill;

import com.fasterxml.jackson.databind.annotation.JsonDeserialize;
import com.zeroone.star.project.support.j9.waybill.StrictLongDeserializer;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import lombok.Data;

/**
 * 完成运输请求。
 */
@Data
@Schema(description = "完成运输请求")
public class FinishTransportDTO {

    @Schema(description = "运单ID，对应t_waybill.waybill_id", example = "1", defaultValue = "1",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "运单ID不能为空")
    @Positive(message = "运单ID必须大于0")
    @JsonDeserialize(using = StrictLongDeserializer.class)
    private Long waybillId;
}
