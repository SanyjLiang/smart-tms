package com.zeroone.star.project.vo.j7.oil.etcm;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

@Getter
@Setter
@ToString
@Schema(description = "油卡管理ETC管理VO")
public class EtcmIdVO {
    @Schema(description = "ETCID", example = "1",requiredMode = Schema.RequiredMode.REQUIRED)
    private Long etcId;
    @Schema(description = "ETC卡号", example = "1234567890", requiredMode = Schema.RequiredMode.REQUIRED)
    private String etcNo;
}
