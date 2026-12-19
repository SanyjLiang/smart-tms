package com.zeroone.star.j9.transport.waybill.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.math.BigDecimal;
import java.time.LocalDateTime;

/** 收款单。 */
@Getter
@Setter
@TableName("t_receive_order")
public class ReceiveOrderDO {
    @TableId(value = "receive_order_id", type = IdType.ASSIGN_ID)
    private Long receiveOrderId;

    /** 收款单业务编号，展示在关联运单的收款单号列表中。 */
    private String receiveOrderNumber;
    private Long shipperId;
    private Long enterpriseId;
    private Boolean makeInvoiceFlag;
    private BigDecimal totalAmount;
    private BigDecimal taxPoint;
    private String remark;
    private LocalDateTime accountPeriodDate;
    private Integer checkStatus;
    private Long checkUserId;
    private String checkUserName;
    private String checkAttachment;
    private String checkRemark;
    private LocalDateTime checkTime;
    private Integer invoiceStatus;
    /** 核销状态，运单列表以值 1 识别已核销的收款单。 */
    private Integer verificationFlag;
    private String billAttachment;
    private String attachment;
    private LocalDateTime businessDate;

    @TableLogic(value = "0", delval = "1")
    private Boolean deletedFlag;

    private Long createUserId;
    private String createUserName;
    private Long updateUserId;
    private Long updateVersion;
    private LocalDateTime createTime;
    private LocalDateTime updateTime;
}
