package com.zeroone.star.j9.transport.waybill.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 付款单收款信息持久化对象，对应t_pay_order_receive。
 *
 * @author 陈逍遥
 * @since 2026-11-25
 */
@Getter
@Setter
@ToString
@TableName("t_pay_order_receive")
public class PayOrderReceiveDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /** 付款单-收款id。 */
    @TableId(value = "pay_order_receive_id", type = IdType.ASSIGN_ID)
    private Long payOrderReceiveId;

    /** 付款单id。 */
    @TableField("pay_order_id")
    private Long payOrderId;

    /** 收款银行类型。 */
    @TableField("receive_bank_type")
    private String receiveBankType;

    /** 收款银行。 */
    @TableField("receive_bank_name")
    private String receiveBankName;

    /** 收款支行。 */
    @TableField("receive_bank_branch_name")
    private String receiveBankBranchName;

    /** 收款账户名。 */
    @TableField("receive_account_name")
    private String receiveAccountName;

    /** 收款银行账号。 */
    @TableField("receive_bank_account")
    private String receiveBankAccount;

    /** 创建时间。 */
    @TableField("create_time")
    private LocalDateTime createTime;

    /** 更新时间。 */
    @TableField("update_time")
    private LocalDateTime updateTime;
}
