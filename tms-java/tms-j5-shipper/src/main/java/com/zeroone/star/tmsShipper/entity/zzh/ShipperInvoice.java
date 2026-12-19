package com.zeroone.star.tmsShipper.entity.zzh;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

@Data
@TableName("t_shipper_invoice")
public class ShipperInvoice implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "invoice_id", type = IdType.ASSIGN_ID)
    private Long invoiceId;

    private Long shipperId;
    private String invoiceNo;
    private String invoiceName;
    private String invoicePhone;
    private String invoiceBankName;
    private String invoiceBankAccount;
    private String invoiceBankNo;
    private String invoiceBankAddress;
    private String loanCardNo;
    private String invoiceAddress;
    private String attachment;
    private Integer disableFlag;

    @TableLogic(value = "0", delval = "1")
    private Integer deletedFlag;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
