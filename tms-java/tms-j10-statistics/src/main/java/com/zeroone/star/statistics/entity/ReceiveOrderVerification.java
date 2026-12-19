package com.zeroone.star.statistics.entity;

import java.math.BigDecimal;
import com.baomidou.mybatisplus.annotation.TableName;
import com.baomidou.mybatisplus.annotation.IdType;
import java.time.LocalDateTime;
import com.baomidou.mybatisplus.annotation.TableId;
import java.io.Serializable;
import lombok.Data;
import lombok.EqualsAndHashCode;
import lombok.experimental.Accessors;

/**
 * <p>
 * 收款单-核销记录
 * </p>
 *
 * @author xiaohan
 * @since 2026-11-25
 */
@Data
@EqualsAndHashCode(callSuper = false)
@Accessors(chain = true)
@TableName("t_receive_order_verification")
public class ReceiveOrderVerification implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "record_id", type = IdType.AUTO)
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

    private LocalDateTime createTime;

    private LocalDateTime updateTime;


}
