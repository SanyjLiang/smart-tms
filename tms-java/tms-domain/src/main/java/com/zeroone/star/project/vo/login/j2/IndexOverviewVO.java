package com.zeroone.star.project.vo.login.j2;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>描述：首页数字概览展示对象</p>
 *
 * @author 你的名字
 * @version 1.0.0
 */
@Data
@Schema(description = "首页数字概览")
public class IndexOverviewVO {

    @Schema(description = "司机数量", example = "5")
    private Long driverCount;

    @Schema(description = "车辆数量", example = "3")
    private Long vehicleCount;

    @Schema(description = "订单数量", example = "5")
    private Long orderCount;

    @Schema(description = "运单数量", example = "6")
    private Long waybillCount;
}
