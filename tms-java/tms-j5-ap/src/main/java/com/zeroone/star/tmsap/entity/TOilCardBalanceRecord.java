package com.zeroone.star.tmsap.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

@Getter
@Setter
@ToString
@TableName("t_oil_card_balance_record")
public class TOilCardBalanceRecord implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "balance_record_id", type = IdType.ASSIGN_ID)
    private Long balanceRecordId;

    /** 流水号 */
    private String balanceRecordNo;
    private Long oilCardId;
    private Integer oilCardType;
    /** 交易记录类型 */
    private Integer recordType;
    private String recordTypeDesc;
    private BigDecimal beforeBalance;
    private BigDecimal changeBalance;
    private BigDecimal afterBalance;
    private Long relatedRecordId;
    private String remark;
    private LocalDateTime transactionTime;
    private Long createUserId;
    private String createUserName;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}