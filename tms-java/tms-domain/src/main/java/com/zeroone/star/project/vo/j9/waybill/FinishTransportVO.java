package com.zeroone.star.project.vo.j9.waybill;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDateTime;

/**
 * 完成运输响应，状态值沿用t_waybill定义。
 */
@Data
@Schema(description = "完成运输结果")
public class FinishTransportVO {

    @Schema(description = "运单ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long waybillId;

    @Schema(description = "运单状态，30表示运输完成", example = "30", allowableValues = {"30"},
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer waybillStatus;

    @Schema(description = "完成时间，对应t_waybill.complete_time", type = "string",
            example = "2026-11-21 10:30:00", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime completeTime;
}
