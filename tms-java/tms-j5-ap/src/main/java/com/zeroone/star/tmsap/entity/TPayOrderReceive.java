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
@TableName("t_pay_order_receive")
public class TPayOrderReceive implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 收款信息id
     */
    @TableId(value = "pay_order_receive_id", type = IdType.ASSIGN_ID)
    private Long payOrderReceiveId;

    /**
     * 付款单id
     */
    private Long payOrderId;

    /**
     * 收款银行类型
     */
    private String receiveBankType;

    /**
     * 收款银行
     */
    private String receiveBankName;

    /**
     * 收款支行
     */
    private String receiveBankBranchName;

    /**
     * 收款账户名
     */
    private String receiveAccountName;

    /**
     * 收款银行账号
     */
    private String receiveBankAccount;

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
