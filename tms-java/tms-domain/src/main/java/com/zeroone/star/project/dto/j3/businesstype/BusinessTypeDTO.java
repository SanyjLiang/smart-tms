package com.zeroone.star.project.dto.j3.businesstype;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;
import java.io.Serializable;

/**
 * <p>
 * 描述：业务类型数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "业务类型数据对象")
public class BusinessTypeDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @NotNull(message = "业务类型ID不能为空")
    @Positive(message = "业务类型ID必须大于0")
    @Schema(description = "业务类型ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long businessTypeId;

    @NotBlank(message = "业务类型名称不能为空")
    @Size(max = 255, message = "业务类型名称长度不能超过255")
    @Schema(description = "业务类型名称", example = "出口海运", requiredMode = Schema.RequiredMode.REQUIRED)
    private String businessTypeName;

    @NotBlank(message = "业务代码不能为空")
    @Size(max = 255, message = "业务代码长度不能超过255")
    @Schema(description = "业务代码", example = "EXPORT_SEA", requiredMode = Schema.RequiredMode.REQUIRED)
    private String businessTypeCode;

    @NotNull(message = "运输类型（1去程 2回程 3短驳）不能为空")
    @Schema(description = "运输类型（1去程 2回程 3短驳）", example = "1", allowableValues = {"1", "2", "3"}, requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer tripType;

    @NotNull(message = "默认状态不能为空")
    @Schema(description = "默认状态（0否 1是）", example = "0", allowableValues = {"0", "1"}, requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer defaultFlag;

    @Schema(description = "禁用状态（0启用 1禁用）", example = "0", defaultValue = "0", allowableValues = {"0", "1"})
    private Integer disabledFlag = 0;
}
