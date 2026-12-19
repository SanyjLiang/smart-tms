package com.zeroone.star.project.dto.j9.contract;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.time.LocalDateTime;

@Data
@Schema(description = "更新合同")
public class ContractUpdateDTO {

    @Schema(description = "合同ID")
    @NotNull(message = "合同ID不能为空")
    private Long contractId;

    @Schema(description = "合同形式：线上签约、线下签约")
    @NotNull(message = "合同形式不能为空")
    private Integer signType;

    @Schema(description = "合同编号")
    @Size(max = 255, message = "合同编号不能超过255个字符")
    private String contractCode;

    @Schema(description = "合同名称")
    @NotNull(message = "合同名称不能为空")
    @Size(max = 255, message = "合同名称不能超过255个字符")
    private String contractName;

    @Schema(description = "合同类型")
    @NotNull(message = "合同类型不能为空")
    private Integer contractType;

    @Schema(description = "模板ID")
    private Long templateId;

    @Schema(description = "合同负责人")
    private Long responsibleUserId;

    @Schema(description = "合同有效期")
    @NotNull(message = "合同有效期不能为空")
    private LocalDateTime expirationDate;

    @Schema(description = "备注")
    @Size(max = 1000, message = "备注不能超过1000个字符")
    private String remark;

    @Schema(description = "合同附件")
    @Size(max = 255, message = "合同附件不能超过255个字符")
    private String contractFile;

    @Schema(description = "签署人类型")
    private String signerType;

    @Schema(description = "签署人归属ID")
    private Long signerBelongId;

    @Schema(description = "运单ID")
    private Long waybillId;

    @Schema(description = "运单号")
    private String waybillNumber;
}
