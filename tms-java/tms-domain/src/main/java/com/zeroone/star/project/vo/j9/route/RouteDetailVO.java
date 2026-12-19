package com.zeroone.star.project.vo.j9.route;

import com.zeroone.star.project.dto.j9.route.RouteLocationDTO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import java.math.BigDecimal;
import java.util.List;

@Data
@Schema(description = "运输路线详情，用于查看和表单回填")
public class RouteDetailVO {

    @Schema(description = "运输路线 ID", example = "4")
    private Long transportRouteId;

    @Schema(description = "运输路线名称", example = "洛阳-郑州")
    private String transportRouteName;

    @Schema(description = "运输类型：1002998-集装箱，1002996-普货",
            example = "1002998", allowableValues = {"1002998", "1002996"})
    private Long transportRouteType;

    @Schema(description = "已保存的里程（千米）", example = "90.00")
    private BigDecimal mileage;

    @Schema(description = "路线状态：false-启用，true-禁用", example = "false")
    private Boolean disabledFlag;

    @Schema(description = "路线地点列表，以 type 标识地点类型，同类地点保留原顺序")
    private List<RouteLocationDTO> pathList;
}
