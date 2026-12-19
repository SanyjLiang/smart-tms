package com.zeroone.star.project.dto.j9.route;

import com.fasterxml.jackson.annotation.JsonIgnore;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.AssertTrue;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;
import java.util.List;
import java.util.Set;
import java.util.stream.Collectors;

@Data
@Schema(description = "运输路线及有序地点")
public class RoutePlanDTO {

    @Size(max = 200, message = "路线名称最多 200 字符")
    @Schema(description = "运输路线名称", example = "洛阳-郑州")
    private String transportRouteName;

    @NotNull(message = "运输类型不能为空")
    @Schema(description = "运输类型：1002998-集装箱，1002996-普货",
            example = "1002998", allowableValues = {"1002998", "1002996"})
    private Long transportRouteType;

    @Valid
    @NotEmpty(message = "路线地点不能为空")
    @Size(max = 20, message = "路线地点最多 20 个")
    @Schema(description = "集装箱须含提箱点和还箱点，装卸点可选。普货仅含装卸点，且各至少一个。"
            + "按提箱、装货、卸货、还箱顺序计程，同类地点按列表顺序。")
    private List<@NotNull(message = "路线地点不能为空") RouteLocationDTO> pathList;

    @JsonIgnore
    @AssertTrue(message = "运输类型或路线地点组合不符合要求")
    public boolean isRoutePathValid() {
        if (transportRouteType == null || pathList == null || pathList.isEmpty()) {
            return true;
        }

        Set<Integer> pathTypes = pathList.stream()
                .filter(location -> location != null && location.getType() != null)
                .map(RouteLocationDTO::getType)
                .collect(Collectors.toSet());
        return transportRouteType == 1002998L
                ? pathTypes.containsAll(Set.of(1, 4))
                : transportRouteType == 1002996L && pathTypes.equals(Set.of(2, 3));
    }
}
