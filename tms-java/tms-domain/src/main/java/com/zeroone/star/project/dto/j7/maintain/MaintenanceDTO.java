package com.zeroone.star.project.dto.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import lombok.EqualsAndHashCode;

@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "修改保养数据对象")
public class MaintenanceDTO extends MaintenanceAddDTO {

    private static final long serialVersionUID = 1L;

    @Schema(description = "保养表ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "保养记录ID不能为空")
    private Long maintenanceId;
}
