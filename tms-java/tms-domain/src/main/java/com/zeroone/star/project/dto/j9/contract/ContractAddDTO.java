package com.zeroone.star.project.dto.j9.contract;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.fasterxml.jackson.annotation.JsonIgnore;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.AssertTrue;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.time.LocalDateTime;

/**
 * <p>
 * 合同添加DTO
 * </p>
 */
@Data
@Schema(description = "创建合同")
public class ContractAddDTO {
    @Schema(description = "合同形式：1=线上签约，2=线下签约", example = "1")
    @NotNull(message = "合同形式不能为空")
    private Integer signType;

    @Schema(description = "合同类型", example = "1")
    @NotNull(message = "合同类型不能为空")
    private Integer contractType;

    @Schema(description = "合同编号（线下签约时手填必填，线上签约由后端生成不传）")
    @Size(max = 255, message = "合同编号不能超过255个字符")
    private String contractCode;

    @Schema(description = "合同名称")
    @NotBlank(message = "合同名称不能为空")
    @Size(max = 255, message = "合同名称不能超过255个字符")
    private String contractName;

    @Schema(description = "合同负责人")
    @NotNull(message = "合同负责人不能为空")
    private Long responsibleUserId;

    @Schema(description = "合同模板")
    @NotNull(message = "合同模板不能为空")
    private Long templateId;

    @Schema(description = "合同有效期（yyyy-MM-dd）", example = "2027-11-20")
    @NotNull(message = "合同有效期不能为空")
    @JsonFormat(pattern = "yyyy-MM-dd")
    private LocalDateTime expirationDate;

    @Schema(description = "备注")
    @Size(max = 1000, message = "附件不能超过1000个字符")
    private String remark;

    @Schema(description = "合同附件")
    @Size(max = 255, message = "合同附件不能超过255个字符")
    private String contractFile;

    @Schema(description = "签署人类型（货主/车队/司机），线上签约时必填")
    private String signerType;

    @Schema(description = "签署人归属ID（货主/车队/司机），线上签约时必填")
    private Long signerBelongId;


    /**
     * 根据签署类型做双向校验：
     * 1=线上签约：必须选择签署人（signerType + signerBelongId），不能上传附件；合同编号由后端生成，不校验。
     * 2=线下签约：必须手填合同编号、上传合同附件（不拦截前端带回的签署人信息）。
     */
    @AssertTrue(message = "线上签约必须选择签署人且不能上传附件；线下签约必须填写合同编号并上传合同附件")
    @JsonIgnore
    public boolean isSignInfoValid() {
        if (signType == null) {
            return false;
        }
        boolean hasCode = contractCode != null && !contractCode.isBlank();
        boolean hasFile = contractFile != null && !contractFile.isBlank();
        boolean hasSigner = signerType != null && !signerType.isBlank() && signerBelongId != null;
        if (signType == 1) {
            return hasSigner && !hasFile;
        }
        if (signType == 2) {
            // 线下不要求签署人，但前端可能原样带回 signerType/signerBelongId，不能因此拦截
            return hasCode && hasFile;
        }
        return false;
    }
}
