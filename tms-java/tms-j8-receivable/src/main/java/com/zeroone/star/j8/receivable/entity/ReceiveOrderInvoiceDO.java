package com.zeroone.star.j8.receivable.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：开票信息表（t_receive_order_invoice）数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Java组
 * @version 1.0.0
 */
@Data
@TableName("t_receive_order_invoice")
public class ReceiveOrderInvoiceDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /** 唯一ID（表未设自增，由应用生成雪花ID） */
    @TableId(value = "receive_order_invoice_id", type = IdType.ASSIGN_ID)
    private Long receiveOrderInvoiceId;

    /** 收款单ID */
    private Long receiveOrderId;

    /** 发票类型 */
    private Integer invoiceType;

    /** 发票种类 */
    private Integer invoiceKindType;

    /** 开票金额 */
    private BigDecimal invoiceAmount;

    /** 纳税人识别号 */
    private String invoiceNo;

    /** 开票抬头 */
    private String invoiceName;

    /** 开票电话 */
    private String invoicePhone;

    /** 开票银行 */
    private String invoiceBankName;

    /** 开户行号 */
    private String invoiceBankNo;

    /** 开票地址 */
    private String invoiceAddress;

    /** 快递单号 */
    private String courierNumber;

    /** 开票状态：1 正常，2 已作废 */
    private Integer invoiceStatus;

    /** 开票人ID */
    private Long invoiceUserId;

    /** 开票人姓名 */
    private String invoiceUserName;

    /** 发票号 */
    private String invoiceNumber;

    /** 开票备注 */
    private String invoiceRemark;

    /** 附件 */
    private String invoiceAttachment;

    /** 开票时间 */
    private LocalDateTime invoiceTime;

    /** 创建时间 */
    private LocalDateTime createTime;

    /** 更新时间 */
    private LocalDateTime updateTime;
}
