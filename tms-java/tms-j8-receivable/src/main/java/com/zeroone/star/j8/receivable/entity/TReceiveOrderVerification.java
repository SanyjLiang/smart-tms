package com.zeroone.star.j8.receivable.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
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
 * 收款单-核销记录
 * </p>
 *
 * @author saber
 * @since 2026-11-24
 */
@Getter
@Setter
@ToString
@TableName("t_receive_order_verification")
public class TReceiveOrderVerification implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId("record_id")
    private Long recordId;

    private Long receiveOrderId;

    /**
     * 收款公司
     */
    private Long enterpriseId;

    /**
     * 开户银行
     */
    private String bankName;

    /**
     * 账户名称
     */
    private String accountName;

    /**
     * 账号
     */
    private String accountNumber;

    /**
     * 付款时间
     */
    private LocalDateTime verificationTime;

    /**
     * 付款金额
     */
    private BigDecimal verificationAmount;

    /**
     * 凭证
     */
    private String attachment;

    /**
     * 流水单号
     */
    private String sequenceCode;

    /**
     * 备注
     */
    private String remark;

    /**
     * 创建人
     */
    private Long createUserId;

    /**
     * 创建人名称
     */
    private String createUserName;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
