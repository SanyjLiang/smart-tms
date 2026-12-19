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
import java.time.LocalDateTime;

@Getter
@Setter
@ToString
@TableName("t_pay_order_payment")
public class TPayOrderPayment implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 付款信息id
     */
    @TableId(value = "pay_order_payment_id", type = IdType.ASSIGN_ID)
    private Long payOrderPaymentId;

    /**
     * 付款单id
     */
    private Long payOrderId;

    /**
     * 付款银行
     */
    private String payBankName;

    /**
     * 付款账户名
     */
    private String payAccountName;

    /**
     * 付款银行账号
     */
    private String payBankAccount;

    /**
     * 创建人id
     */
    private Long createUserId;

    /**
     * 创建人名称
     */
    private String createUserName;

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
