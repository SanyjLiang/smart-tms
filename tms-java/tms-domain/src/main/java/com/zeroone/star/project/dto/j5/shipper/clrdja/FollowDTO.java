package com.zeroone.star.project.dto.j5.shipper.clrdja;

import io.swagger.v3.oas.annotations.media.Schema;

public class FollowDTO extends FollowAddDTO {
    @Schema(description = "跟进ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long businessTypeId;
}
