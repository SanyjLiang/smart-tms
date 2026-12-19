package com.zeroone.star.tmsShipper.entity.mzj;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：货主开票信息 t_shipper_invoice
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */
@Getter
@Setter
@ToString
@TableName("t_shipper_invoice")
public class TShipperInvoice implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 主键ID
     */
    @TableId("invoice_id")
    private Long invoiceId;

    /**
     * 货主id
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
     * 禁用标识：0否 1是
     */
    private Integer disableFlag;

    /**
     * 删除标识：0否 1是
     */
    @TableLogic(value = "0", delval = "1")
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
