package com.zeroone.star.project.dto.j9.route;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import lombok.Data;
import lombok.EqualsAndHashCode;

@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "修改运输路线的表单")
public class RouteUpdateDTO extends RouteSaveDTO {

    @NotNull(message = "运输路线 ID 不能为空")
    @Positive(message = "运输路线 ID 必须为正数")
    @Schema(description = "运输路线 ID", example = "4")
    private Long transportRouteId;
}
