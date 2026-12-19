package com.zeroone.star.tmsShipper.entity;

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

/**
 * <p>
 * 收款单-开票信息
 * </p>
 *
 * @author jia
 * @since 2026-11-24
 */
@Getter
@Setter
@ToString
@TableName("t_receive_order_invoice")
public class TReceiveOrderInvoice implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 唯一ID
     */
    @TableId(value = "receive_order_invoice_id", type = IdType.ASSIGN_ID)
    private Long receiveOrderInvoiceId;

    /**
     * 收款单ID
     */
    private Long receiveOrderId;

    /**
     * 发票类型
     */
    private Integer invoiceType;

    /**
     * 发票种类
     */
    private Integer invoiceKindType;

    /**
     * 开票金额
     */
    private BigDecimal invoiceAmount;

    /**
     * 纳税人识别号
     */
    private String invoiceNo;

    /**
     * 开票抬头
     */
    private String invoiceName;

    /**
     * 开票电话
     */
    private String invoicePhone;

    /**
     * 开票银行
     */
    private String invoiceBankName;

    /**
     * 开户行号
     */
    private String invoiceBankNo;

    /**
     * 开票地址
     */
    private String invoiceAddress;

    /**
     * 快递单号
     */
    private String courierNumber;

    /**
     * 开票状态，默认1
     */
    private Integer invoiceStatus;

    /**
     * 开票人员
     */
    private Long invoiceUserId;

    /**
     * 开票人姓名
     */
    private String invoiceUserName;

    /**
     * 发票号
     */
    private String invoiceNumber;

    /**
     * 开票备注
     */
    private String invoiceRemark;

    /**
     * 附件
     */
    private String invoiceAttachment;

    /**
     * 开票时间
     */
    private LocalDateTime invoiceTime;

    /**
     * 创建时间
     */
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
