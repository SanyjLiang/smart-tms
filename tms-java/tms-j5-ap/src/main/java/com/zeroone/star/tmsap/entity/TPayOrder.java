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
import java.math.BigDecimal;
import java.time.LocalDateTime;

@Getter
@Setter
@ToString
@TableName("t_pay_order")
public class TPayOrder implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 付款单id
     */
    @TableId(value = "pay_order_id", type = IdType.ASSIGN_ID)
    private Long payOrderId;

    /**
     * 付款单号
     */
    private String payOrderNumber;

    /**
     * 订单id
     */
    private Long orderId;

    /**
     * 单据类型 1普通 2网络 3安联
     */
    private Integer orderType;

    /**
     * 网货企业id
     */
    private Long nftEnterpriseId;

    /**
     * 运单id
     */
    private Long waybillId;

    /**
     * 付款单类型
     */
    private Integer payOrderType;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 货主id
     */
    private Long shipperId;

    /**
     * 司机id
     */
    private Long driverId;

    /**
     * 车辆id
     */
    private Long vehicleId;

    /**
     * 车队id
     */
    private Long fleetId;

    /**
     * 油卡id
     */
    private Long oilCardId;

    /**
     * 应付总金额
     */
    private BigDecimal payableTotalAmount;

    /**
     * 已支付总金额
     */
    private BigDecimal paidTotalAmount;

    /**
     * 凭证附件
     */
    private String attachment;

    /**
     * 交易流水号
     */
    private String sequenceCode;

    /**
     * 付款时间
     */
    private LocalDateTime payTime;

    /**
     * 审核状态
     */
    private Integer auditStatus;

    /**
     * 付款单状态
     */
    private Integer payOrderStatus;

    /**
     * 是否核销
     */
    private Integer verificationFlag;

    /**
     * 备注
     */
    private String remark;

    /**
     * 审批流id
     */
    private Long flowInstanceId;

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
