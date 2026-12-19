package com.zeroone.star.project.query.j9.route;

import com.fasterxml.jackson.annotation.JsonIgnore;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.AssertTrue;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

@Data
@Schema(description = "路线名称列表查询参数")
public class RouteNameQuery {

    @Schema(implementation = Long.class, description = "路线运输类型：1002998-集装箱，1002996-普货", example = "1002998",
            allowableValues = {"1002998", "1002996"}, requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "路线类型不能为空")
    private Long routeType;

    @JsonIgnore
    @AssertTrue(message = "路线类型只允许 1002998 或 1002996")
    public boolean isRouteTypeValid() {
        return routeType == null || routeType == 1002998L || routeType == 1002996L;
    }
}
