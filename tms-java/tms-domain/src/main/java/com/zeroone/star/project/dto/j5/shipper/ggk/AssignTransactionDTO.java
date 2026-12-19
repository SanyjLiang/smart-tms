package com.zeroone.star.project.dto.j5.shipper.ggk;
import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.util.Date;

@Schema(description = "分配业务负责人的DTO，对应表为")
@Data
public class AssignTransactionDTO {
    @Schema(description = "货主id")
    private Long shipperId;
    @Schema(description = "业务负责人id")
    private Long managerId;
}
