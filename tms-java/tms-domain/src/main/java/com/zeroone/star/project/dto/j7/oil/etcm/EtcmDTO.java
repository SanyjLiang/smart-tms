package com.zeroone.star.project.dto.j7.oil.etcm;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

@Getter
@Setter
@ToString
public class EtcmDTO extends EtcmAddDTO{
    @Schema(description = "ETCID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long etcId;
}
