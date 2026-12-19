package com.zeroone.star.project.dto.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.time.LocalDateTime;

@Data
@Schema(description = "根据运单生成合同参数")
public class WaybillContractCreateDTO {

    @NotNull(message = "运单ID不能为空")
    @Positive(message = "运单ID必须大于0")
    @Schema(description = "运单ID", example = "1001",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Long waybillId;

    @NotNull(message = "合同形式不能为空")
    @Schema(description = "合同形式：1-线上签约，2-线下签约",
            example = "1", allowableValues = {"1", "2"},
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer signType;

    @NotBlank(message = "合同名称不能为空")
    @Size(max = 200, message = "合同名称最多200个字符")
    @Schema(description = "合同名称", example = "零一物流承运合同",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String contractName;

    @NotNull(message = "合同类型不能为空")
    @Schema(description = "合同类型ID", example = "1",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer contractType;

    @NotNull(message = "合同模板不能为空")
    @Schema(description = "合同模板ID", example = "2001",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Long templateId;

    @NotNull(message = "合同有效期不能为空")
    @Schema(description = "合同有效期", example = "2027-11-20 23:59:59",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private LocalDateTime expirationDate;

    @Schema(description = "备注", example = "根据运单生成")
    private String remark;

    @Schema(description = "线下合同附件；线上合同不传")
    private String contractFile;

    @Schema(hidden = true)
    private String contractCode;
}