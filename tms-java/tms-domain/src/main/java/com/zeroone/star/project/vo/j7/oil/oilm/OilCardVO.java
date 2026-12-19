package com.zeroone.star.project.vo.j7.oil.oilm;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：油卡列表视图对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author jiuwei
 * @version 1.0.0
 */
@Data
@Schema(description = "油卡视图对象")
public class OilCardVO {

    @Schema(description = "油卡ID", example = "278319282931")
    private Long oilCardId;

    @Schema(description = "油卡卡号", example = "278319282931")
    private String oilCardNo;

    @Schema(description = "主卡ID（0表示本卡是主卡）", example = "0")
    private Long masterOilCardId;

    @Schema(description = "主卡卡号（副卡列表显示）", example = "278319282931")
    private String masterOilCardNo;

    @Schema(description = "油卡类型：1主卡 2副卡", example = "1")
    private Integer type;

    @Schema(description = "油卡类型名称", example = "主卡")
    private String typeName;

    @Schema(description = "所属公司ID", example = "1")
    private Long enterpriseId;

    @Schema(description = "所属公司名称", example = "某某物流有限公司")
    private String enterpriseName;

    @Schema(description = "油卡品牌", example = "中石化")
    private String brand;

    @Schema(description = "燃料类型", example = "2")
    private Integer fuelType;

    @Schema(description = "燃料类型名称", example = "柴油")
    private String fuelTypeName;

    @Schema(description = "用途", example = "干线运输")
    private String purpose;

    @Schema(description = "是否定点加油：true是 false否", example = "false")
    private Boolean fixedPointFlag;

    @Schema(description = "取卡时间", example = "2026-03-28 00:00:00")
    private LocalDateTime useTime;

    @Schema(description = "领取人ID", example = "1001")
    private Long receiveUserId;

    @Schema(description = "领取人姓名", example = "张三")
    private String receiveUserName;

    @Schema(description = "持卡司机ID", example = "2001")
    private Long useDriverId;

    @Schema(description = "持卡司机姓名", example = "张翠山")
    private String driverName;

    @Schema(description = "当前持卡车ID", example = "3001")
    private Long useVehicleId;

    @Schema(description = "当前持卡车牌号", example = "豫A12345")
    private String vehicleNumber;

    @Schema(description = "期初余额", example = "0.00")
    private BigDecimal beginBalance;

    @Schema(description = "当前余额", example = "100.00")
    private BigDecimal balance;

    @Schema(description = "待分配金额", example = "0.00")
    private BigDecimal preDistributionBalance;

    @Schema(description = "计划充值金额", example = "200.00")
    private BigDecimal preRechargeAmount;

    @Schema(description = "充值金额（累计）",example = "900.00")
    private BigDecimal rechargeAmount;

    @Schema(description = "油卡状态：true禁用 false启用", example = "false")
    private Boolean disabledFlag;

    @Schema(description = "创建人ID", example = "1001")
    private Long createUserId;

    @Schema(description = "创建人", example = "1024lab")
    private String createUserName;

    @Schema(description = "创建时间", example = "2026-03-28 00:00:00")
    private LocalDateTime createTime;

    @Schema(description = "副卡分配金额（副卡合计）", example = "500.00")
    private BigDecimal distributeBalance;
}
