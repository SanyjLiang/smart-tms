package com.zeroone.star.project.dto.j7.oil.oilm;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

@Data
@Schema(description = "副卡导入参数")
public class SlaveOilCardImportDTO {

    @NotNull(message = "燃料类型不能为空")
    @Min(value = 1, message = "燃料类型须为 1 或 2")
    @Max(value = 2, message = "燃料类型须为 1 或 2")
    @Schema(description = "燃料类型，1 专卡，2 普卡", example = "1")
    private Integer fuelType;
}
