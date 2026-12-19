package com.zeroone.star.project.dto.j5.shipper.ggk;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
@Schema(description = "批量审核DTO，来源于t_shipper表")
public class pdresultDTO {
    @Schema(description = "货主id")
    private Long shipperId;
}
