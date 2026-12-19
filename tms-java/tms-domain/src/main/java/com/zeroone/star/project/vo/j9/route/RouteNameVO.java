package com.zeroone.star.project.vo.j9.route;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
@Schema(description = "路线名称列表项")
public class RouteNameVO {

    @Schema(description = "路线ID（唯一标识）", example = "1")
    private Long id;

    @Schema(description = "路线名称", example = "洛阳-北京")
    private String routeName;
}
