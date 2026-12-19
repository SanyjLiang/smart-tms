package com.zeroone.star.project.dto.j7.oil.etcm;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

@Getter
@Setter
@ToString
@Schema(description = "添加数据传输对象")
public class EtcmAddDTO {
    @Schema(description = "ETC卡号", example = "1234567890", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "ETC卡号不能为空")
    private String etcNo;
    @Schema(description = "使用司机ID", example = "1", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private Long userId;
    @Schema(description = "绑定车辆ID", example = "1", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private Long useVehicleId;
    @Schema(description = "ETC密码", example = "123456", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "ETC密码不能为空")
    private String password;
    @Schema(description = "禁用标志", example = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Boolean disabledFlag;
    @Schema(description = "备注", example = "备注", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String remark;
}
