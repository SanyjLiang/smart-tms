package com.zeroone.star.project.dto.j5.shipper.ggk;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
@Schema(description = "油卡作废应付DTO")
public class oilcardoutDTO {
    @Schema(description = "付款单状态(0为未付款，1为已作废)")
    private int payOrderStatus;
    @Schema(description = "付款单号")
    private String payOrderNumber;
}
