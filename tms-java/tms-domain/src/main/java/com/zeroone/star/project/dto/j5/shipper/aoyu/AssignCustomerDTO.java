package com.zeroone.star.project.dto.j5.shipper.aoyu;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.util.List;


@Data
@Schema(description = "分配客服负责人DTO")
public class AssignCustomerDTO {
    @Schema(description = "货主ID列表", requiredMode = Schema.RequiredMode.REQUIRED)
    private List<Long> shipperIdList;
    @Schema(description = "负责人ID列表", requiredMode = Schema.RequiredMode.REQUIRED)
    private List<Long> employeeIdList;
    @Schema(description = "负责人类型，客服=1", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer principalType;
}

