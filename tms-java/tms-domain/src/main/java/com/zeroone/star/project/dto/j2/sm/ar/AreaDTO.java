package com.zeroone.star.project.dto.j2.sm.ar;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * 修改地区传输对象。
 *
 * <p>
 * 当前编辑功能只修改地区名称和地区全称，
 * areaCode 用于定位被修改的地区，不允许修改主键。
 * 父级地区和地区层级不在本对象中修改。
 * </p>
 *
 * @author aliaosha
 * @version 1.0.0
 */
@Data
@Schema(description = "修改地区传输对象")
public class AreaDTO {

    /**
     * 被修改地区的编码。
     */
    @NotNull(message = "地区编码不能为空")
    @Positive(message = "地区编码必须大于0")
    @Schema(
            description = "地区编码",
            example = "110101",
            requiredMode = Schema.RequiredMode.REQUIRED
    )
    private Long areaCode;

    /**
     * 修改后的地区名称。
     */
    @NotBlank(message = "地区名称不能为空")
    @Size(max = 20, message = "地区名称不能超过20个字符")
    @Schema(
            description = "地区名称",
            example = "东城区",
            requiredMode = Schema.RequiredMode.REQUIRED
    )
    private String areaName;

    /**
     * 修改后的地区全称。
     */
    @NotBlank(message = "地区全称不能为空")
    @Size(max = 50, message = "地区全称不能超过50个字符")
    @Schema(
            description = "地区全称",
            example = "北京市东城区",
            requiredMode = Schema.RequiredMode.REQUIRED
    )
    private String fullName;
}