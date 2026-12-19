package com.zeroone.star.project.dto.j3.cabinet;

import io.swagger.v3.oas.annotations.media.Schema;
import java.math.BigDecimal;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;
import java.io.Serializable;

/**
 * <p>
 * 描述：柜型数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "柜型数据对象")
public class CabinetDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @NotNull(message = "柜型ID不能为空")
    @Positive(message = "柜型ID必须大于0")
    @Schema(description = "柜型ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long cabinetId;

    @NotBlank(message = "柜型名称不能为空")
    @Size(max = 255, message = "柜型名称长度不能超过255")
    @Schema(description = "柜型名称", example = "40HQ", requiredMode = Schema.RequiredMode.REQUIRED)
    private String cabinetName;

    @NotNull(message = "柜型皮重不能为空")
    @Schema(description = "柜型皮重（kg）", example = "3800.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal tare;

    @NotNull(message = "默认状态不能为空")
    @Schema(description = "默认状态（0否 1是）", example = "0", allowableValues = {"0", "1"}, requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer defaultFlag;

    @Schema(description = "禁用状态（0启用 1禁用）", example = "0", defaultValue = "0", allowableValues = {"0", "1"})
    private Integer disabledFlag = 0;
}
