package com.zeroone.star.project.dto.j3.goods;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;
import java.io.Serializable;

/**
 * <p>
 * 描述：新增货物数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "新增货物数据对象")
public class GoodsAddDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @NotBlank(message = "货物名称不能为空")
    @Size(max = 255, message = "货物名称长度不能超过255")
    @Schema(description = "货物名称", example = "家用电器", requiredMode = Schema.RequiredMode.REQUIRED)
    private String goodsName;

    @NotBlank(message = "货物类型不能为空")
    @Size(max = 200, message = "货物类型长度不能超过200")
    @Schema(description = "货物类型", example = "普货", requiredMode = Schema.RequiredMode.REQUIRED)
    private String goodsType;

    @Schema(description = "排序", example = "0", defaultValue = "0")
    private Integer sort = 0;
}
