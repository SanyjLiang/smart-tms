package com.zeroone.star.project.dto.j3.company;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;
import java.io.Serializable;

/**
 * <p>
 * 描述：新增船公司数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "新增船公司数据对象")
public class CompanyAddDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @NotBlank(message = "公司名称不能为空")
    @Size(max = 255, message = "公司名称长度不能超过255")
    @Schema(description = "公司名称", example = "中远海运集运", requiredMode = Schema.RequiredMode.REQUIRED)
    private String companyName;

    @NotBlank(message = "公司编号不能为空")
    @Size(max = 255, message = "公司编号长度不能超过255")
    @Schema(description = "公司编号", example = "COSCO", requiredMode = Schema.RequiredMode.REQUIRED)
    private String companyCode;

    @Size(max = 100, message = "联系人长度不能超过100")
    @Schema(description = "联系人", example = "王强")
    private String contact;

    @Size(max = 100, message = "联系人电话长度不能超过100")
    @Schema(description = "联系人电话", example = "021-60001234")
    private String contactPhone;

    @Size(max = 500, message = "备注长度不能超过500")
    @Schema(description = "备注", example = "长期合作船公司")
    private String remark;

    @Schema(description = "禁用状态（0启用 1禁用）", example = "0", defaultValue = "0", allowableValues = {"0", "1"})
    private Integer disabledFlag = 0;
}
