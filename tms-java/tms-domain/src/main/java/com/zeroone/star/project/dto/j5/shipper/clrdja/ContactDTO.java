package com.zeroone.star.project.dto.j5.shipper.clrdja;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import lombok.Data;

@Data
@Schema(description = "联系人信息")
public class ContactDTO {
    @NotBlank
    @Schema(description = "联系人ID",example = "1",requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private Long contactId;

    @Schema(description = "货主ID",example = "1",requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "货主ID不能为空")
    private Long shipperId;

    @NotBlank(message = "联系人名称不能为空")
    @Schema(description = "联系人名称",example = "张三",requiredMode = Schema.RequiredMode.REQUIRED)
    private String contactName;

    @NotBlank(message = "联系人电话不能为空")
    @Schema(description = "联系人电话",example = "12345678901",requiredMode = Schema.RequiredMode.REQUIRED)
    private String contactPhone;

    @Schema(description = "联系人岗位",example = "CEO",requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String position;

    @Schema(description = "备注",example = "欠我200",requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String remark;
}
