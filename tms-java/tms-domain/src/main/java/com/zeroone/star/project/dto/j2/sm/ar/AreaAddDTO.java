package com.zeroone.star.project.dto.j2.sm.ar;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * 新增地区传输对象。
 *
 * <p>
 * 地区层级不在前端传入，由后端根据 parentCode 对应的父级地区自动计算。
 * parentCode 为 0 时表示新增顶级地区。
 * 地区最多支持 4 级：1省、2市、3县区、4街道乡镇。
 * </p>
 *
 * @author aliaosha
 * @version 1.0.0
 */
@Data
@Schema(description = "新增地区传输对象")
public class AreaAddDTO {

    /**
     * 地区编码，对应 t_area.area_code。
     */
    @NotNull(message = "地区编码不能为空")
    @Positive(message = "地区编码必须大于0")
    @Schema(
            description = "地区编码",
            example = "110000",
            requiredMode = Schema.RequiredMode.REQUIRED
    )
    private Long areaCode;

    /**
     * 父级地区编码，0 表示顶级地区。
     */
    @NotNull(message = "父级地区编码不能为空")
    @Min(value = 0, message = "父级地区编码不能小于0")
    @Schema(
            description = "父级地区编码，新增顶级地区时传0",
            example = "0",
            requiredMode = Schema.RequiredMode.REQUIRED
    )
    private Long parentCode;

    /**
     * 地区名称。
     */
    @NotBlank(message = "地区名称不能为空")
    @Size(max = 20, message = "地区名称不能超过20个字符")
    @Schema(
            description = "地区名称",
            example = "北京市",
            requiredMode = Schema.RequiredMode.REQUIRED
    )
    private String areaName;

    /**
     * 地区全称。
     */
    @NotBlank(message = "地区全称不能为空")
    @Size(max = 50, message = "地区全称不能超过50个字符")
    @Schema(
            description = "地区全称",
            example = "北京市",
            requiredMode = Schema.RequiredMode.REQUIRED
    )
    private String fullName;
}