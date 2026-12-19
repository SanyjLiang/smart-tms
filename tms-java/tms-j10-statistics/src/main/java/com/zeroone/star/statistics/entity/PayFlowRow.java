package com.zeroone.star.statistics.entity;

import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;

/** 付款单查询结果，附件保留数据库中的文件键。 */
@Data
public class PayFlowRow {

    private LocalDateTime payTime;
    private BigDecimal payAmount;
    private String sequenceCode;
    private String payOrderNumber;
    private String remark;
    private String attachment;
    private String createUserName;
    private LocalDateTime createTime;
}
