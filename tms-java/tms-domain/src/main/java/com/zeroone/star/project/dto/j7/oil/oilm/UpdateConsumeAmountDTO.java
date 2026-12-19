package com.zeroone.star.project.dto.j7.oil.oilm;

import cn.hutool.core.date.DateTime;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Digits;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>
 * description:手动消耗主油卡金额
 * <p>
 * @author melon
 * @since 2026-11-19
 */

@Schema(description = "手动消耗")
@Data
public class UpdateConsumeAmountDTO {
    @Schema(description = "创建人ID")
    private Long createUserId;
    @Schema(description = "创建人")
    private String createUserName;
    @Schema(description = "油卡ID")
    private Long oilCardId;
    @Schema(description = "油卡类型")
    private Integer oilCardType;
    @Schema(description = "记录类型")
    private Integer recordType;
    @Schema(description = "记录类型描述")
    private String recordTypeDesc;
    @Digits(integer = 7, fraction = 2, message = "消耗金额最多7位整数数字，其中2位小数")
    @Schema(description = "消耗金额")
    private BigDecimal consumedAmount;
    @Schema(description = "交易时间")
    private DateTime transactionTime;
    @Schema(description = "备注")
    private String remark;
    @Schema(description = "余额记录ID")
    private Long balanceRecordId;
    @Schema(description = "余额记录编号")
    private String balanceRecordNo;
    @Schema(description = "影响副卡ID")
    private Long relatedRecordId;
}
