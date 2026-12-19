package com.zeroone.star.oilcard.entity;

import cn.hutool.core.date.DateTime;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;

@Data
@Schema(description = "副卡余额记录DO")
@TableName("t_oil_card_balance_record")
public class OilCardBalanceRecordDO {
    @TableId(value = "balance_record_id", type = IdType.INPUT)
    private Long balanceRecordId;
    private String balanceRecordNo;
    private Long oilCardId;
    private Integer oilCardType;
    // 记录类型
    private Integer recordType;
    private String recordTypeDesc;
    private BigDecimal beforeBalance;
    private BigDecimal changeBalance;
    private BigDecimal afterBalance;
    // 关联记录ID
    private Long relatedRecordId;
    private String remark;
    // 交易时间
    private LocalDateTime transactionTime;
    private Long createUserId;
    private String createUserName;

}
