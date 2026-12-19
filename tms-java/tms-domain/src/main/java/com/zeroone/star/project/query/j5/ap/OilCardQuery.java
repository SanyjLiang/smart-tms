package com.zeroone.star.project.query.j5.ap;

import io.swagger.v3.oas.annotations.media.Schema;

@Schema(description = "油卡作废传参")
public class OilCardQuery {
    @Schema(description = "油卡卡号")
    private String oilCardNo;
    @Schema(description = "油卡品牌")
    private String brand;
    @Schema(description = "油卡类型")
    private int type;
    @Schema(description = "是否定点加油,0是,1不是",example = "0",requiredMode = Schema.RequiredMode.REQUIRED)
    private int fixedPointFlag;
    @Schema(description = "燃料类型")
    private int fuelType;
    @Schema(description = "持卡司机")
    private int useDriverId;
    @Schema(description = "油卡状态")
    private int disabledFlag;
}
