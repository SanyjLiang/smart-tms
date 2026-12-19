package com.zeroone.star.project.query.j5.shipper.sgzj;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import lombok.Data;

@Data
@Schema(description = "查询邮寄信息")
public class MailAddressQuery {
    @NotNull(message = "货主ID不能为空")
    @Schema(description = "货主ID")
    private Long shipperId;
}
