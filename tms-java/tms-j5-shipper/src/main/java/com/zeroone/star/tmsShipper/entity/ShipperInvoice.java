package com.zeroone.star.tmsShipper.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Data;
import java.time.LocalDateTime;

/**
 * 货主开票信息表 t_shipper_invoice
 */
@Data
@TableName("t_shipper_invoice")
public class ShipperInvoice {

    /**
     * id
     */
    @TableId(value = "invoice_id", type = IdType.AUTO)
    private Long invoiceId;

    /**
     * 往来机构id
     */
    private Long shipperId;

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
     * 银行账号
     */
    private String invoiceBankAccount;

    /**
     * 开户行号
     */
    private String invoiceBankNo;

    /**
     * 开户行地址
     */
    private String invoiceBankAddress;

    /**
     * 中征码
     */
    private String loanCardNo;

    /**
     * 开票地址
     */
    private String invoiceAddress;

    /**
     * 附件
     */
    private String attachment;

    /**
     * 禁用标识 0-启用 1-禁用
     */
    private Integer disableFlag;

    /**
     * 删除标识 逻辑删除
     */
    @TableLogic
    private Integer deletedFlag;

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
