package com.zeroone.star.project.dto.j3.contracttype;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;
import java.io.Serializable;

/**
 * <p>
 * 描述：合同类型数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "合同类型数据对象")
public class ContractTypeDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @NotNull(message = "contract_type_id不能为空")
    @Positive(message = "contract_type_id必须大于0")
    @Schema(description = "合同类型ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long contractTypeId;

    @NotBlank(message = "项目名称不能为空")
    @Size(max = 100, message = "项目名称长度不能超过100")
    @Schema(description = "项目名称", example = "集装箱运输合同", requiredMode = Schema.RequiredMode.REQUIRED)
    private String name;

    @NotNull(message = "排序不能为空")
    @Schema(description = "排序", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer seq;

    @Size(max = 1000, message = "备注长度不能超过1000")
    @Schema(description = "备注", example = "集装箱进出口运输")
    private String remark;

    @NotNull(message = "合同模板id不能为空")
    @Positive(message = "合同模板id必须大于0")
    @Schema(description = "合同模板id", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long templateId;

    @Schema(description = "合同模板类型 1、委托运输协议 5、公路运输合同 10、集装箱运输合同", example = "10", allowableValues = {"1", "5", "10"})
    private Integer templateType;
}
