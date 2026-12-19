package com.zeroone.star.j8.receivable.entity;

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
 * 收款单
 * </p>
 *
 * @author Featherwit022
 * @since 2026-11-23
 */
@Getter
@Setter
@ToString
@TableName("t_receive_order")
public class TReceiveOrder implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 收款单ID
     */
    @TableId(value = "receive_order_id", type = IdType.ASSIGN_ID)
    private Long receiveOrderId;

    /**
     * 收款单号
     */
    private String receiveOrderNumber;

    /**
     * 货主ID
     */
    private Long shipperId;

    /**
     * 订单所属公司
     */
    private Long enterpriseId;

    /**
     * 是否需要开票
     */
    private Boolean makeInvoiceFlag;

    /**
     * 总金额
     */
    private BigDecimal totalAmount;

    /**
     * 税点
     */
    private BigDecimal taxPoint;

    /**
     * 备注
     */
    private String remark;

    /**
     * 账期
     */
    private LocalDateTime accountPeriodDate;

    /**
     * 对账状态，默认1
     */
    private Integer checkStatus;

    /**
     * 对账人
     */
    private Long checkUserId;

    /**
     * 对账人名称
     */
    private String checkUserName;

    /**
     * 对账凭证
     */
    private String checkAttachment;

    /**
     * 对账备注
     */
    private String checkRemark;

    /**
     * 对账时间
     */
    private LocalDateTime checkTime;

    /**
     * 开票状态，默认1
     */
    private Integer invoiceStatus;

    /**
     * 核销状态：默认0
     */
    private Byte verificationFlag;

    /**
     * 上传对账单附件
     */
    private String billAttachment;

    /**
     * 附件
     */
    private String attachment;

    /**
     * 业务日期，账单月份
     */
    private LocalDateTime businessDate;

    /**
     * 删除状态
     */
    private Boolean deletedFlag;

    /**
     * 创建人
     */
    private Long createUserId;

    /**
     * 创建人
     */
    private String createUserName;

    /**
     * 更新人
     */
    private Long updateUserId;

    /**
     * 版本号
     */
    private Long updateVersion;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
