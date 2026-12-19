package com.zeroone.star.project.vo.j9.route;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;

@Data
@Schema(description = "路线列表项")
public class RouteListVO {

    @Schema(description = "路线ID", example = "4")
    private Long transportRouteId;

    @Schema(description = "路线名称", example = "洛阳-北京")
    private String transportRouteName;

    @Schema(description = "路线运输类型：1002998-集装箱，1002996-普货",
            example = "1002998", allowableValues = {"1002998", "1002996"})
    private Long transportRouteType;

    @Schema(description = "提柜地点", example = "河南省洛阳市新安县华山路")
    private String pickupAddress;

    @Schema(description = "装货地点", example = "河南省洛阳市嵩县")
    private String loadingAddress;

    @Schema(description = "卸货地点", example = "北京市北京城区昌平区")
    private String unloadingAddress;

    @Schema(description = "还柜地点", example = "北京市北京城区昌平区京广路")
    private String returnAddress;

    @Schema(description = "里程（公里）", example = "800.00")
    private BigDecimal mileage;

    @Schema(description = "路线状态：false-启用，true-禁用", example = "false")
    private Boolean disabledFlag;

    @Schema(description = "创建人", example = "张三")
    private String createUserName;

    @Schema(description = "创建时间", example = "2026-11-19 09:00:00")
    private LocalDateTime createTime;
}