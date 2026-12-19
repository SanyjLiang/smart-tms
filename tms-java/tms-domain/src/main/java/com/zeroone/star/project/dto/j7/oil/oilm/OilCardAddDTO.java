package com.zeroone.star.project.dto.j7.oil.oilm;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>描述：新增油卡数据传输对象</p>
 * <p>版权：&copy;01星球</p>
 * @author jiuwei
 * @version 1.0.0
 */
@Data
@Schema(description = "新增油卡数据传输对象")
public class OilCardAddDTO {

    @Schema(description = "油卡卡号", example = "278319282931")
    @NotBlank(message = "油卡卡号不能为空")
    private String oilCardNo;

    @Schema(description = "主卡ID（不传或0表示新增主卡，>0表示新增副卡）", example = "0")
    private Long masterOilCardId;

    @Schema(description = "所属公司ID", example = "1")
    private Long enterpriseId;

    @Schema(description = "油卡类型：1主卡 2副卡", example = "1")
    @NotNull(message = "油卡类型不能为空")
    private Integer type;

    @Schema(description = "燃料类型", example = "2")
    @NotNull(message = "燃料类型不能为空")
    private Integer fuelType;

    @Schema(description = "油卡品牌", example = "中石化")
    private String brand;

    @Schema(description = "用途", example = "干线运输")
    private String purpose;

    @Schema(description = "领取人ID", example = "1001")
    private Long receiveUserId;

    @Schema(description = "持卡司机ID", example = "2001")
    private Long useDriverId;

    @Schema(description = "当前持卡车ID", example = "3001")
    private Long useVehicleId;

    @Schema(description = "取卡时间", example = "2026-03-28 00:00:00")
    private LocalDateTime useTime;

    @Schema(description = "期初余额", example = "0.00")
    private BigDecimal beginBalance;

    @Schema(description = "当前余额（不传则默认等于期初余额）", example = "0.00")
    private BigDecimal balance;

    @Schema(description = "待分配金额", example = "0.00")
    private BigDecimal preDistributionBalance;

    @Schema(description = "计划充值金额", example = "0.00")
    private BigDecimal preRechargeAmount;

    @Schema(description = "油卡密码", example = "123456")
    private String password;

    @Schema(description = "备注", example = "备注")
    private String remark;

    @Schema(description = "是否定点加油：true是 false否", example = "false")
    private Boolean fixedPointFlag;

    @Schema(description = "是否禁用：true禁用 false启用", example = "false")
    private Boolean disabledFlag;
}