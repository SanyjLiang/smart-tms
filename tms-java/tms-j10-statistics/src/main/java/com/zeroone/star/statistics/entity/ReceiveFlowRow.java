package com.zeroone.star.statistics.entity;

import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;

/** 应收核销记录与关联收款单、货主的查询结果。 */
@Data
public class ReceiveFlowRow {

    private LocalDateTime verificationTime;
    private String shortName;
    private BigDecimal verificationAmount;
    private String sequenceCode;
    private String receiveOrderNumber;
    private String remark;
    private String attachment;
    private String createUserName;
    private LocalDateTime createTime;
}
