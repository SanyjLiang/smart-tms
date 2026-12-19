package com.zeroone.star.j9.transport.waybill.entity;

import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * 付款申请主单数据对象
 */
@Getter
@Setter
@TableName("t_pay_order")
public class PayOrderDO {

    /**
     * 付款单ID
     */
    @TableId("pay_order_id")
    private Long payOrderId;

    /**
     * 付款单号
     */
    @TableField("pay_order_number")
    private String payOrderNumber;

    /**
     * 订单ID
     */
    @TableField("order_id")
    private Long orderId;

    /**
     * 单据类型：1普通、2网络、3安联
     */
    @TableField("order_type")
    private Integer orderType;

    /**
     * 网货企业ID
     */
    @TableField("nft_enterprise_id")
    private Long nftEnterpriseId;

    /**
     * 运单ID
     */
    @TableField("waybill_id")
    private Long waybillId;

    /**
     * 付款单类型
     */
    @TableField("pay_order_type")
    private Integer payOrderType;

    /**
     * 企业ID
     */
    @TableField("enterprise_id")
    private Long enterpriseId;

    /**
     * 货主ID
     */
    @TableField("shipper_id")
    private Long shipperId;

    /**
     * 司机ID
     */
    @TableField("driver_id")
    private Long driverId;

    /**
     * 车辆ID
     */
    @TableField("vehicle_id")
    private Long vehicleId;

    /**
     * 车队ID
     */
    @TableField("fleet_id")
    private Long fleetId;

    /**
     * 油卡ID
     */
    @TableField("oil_card_id")
    private Long oilCardId;

    /**
     * 应付总金额
     */
    @TableField("payable_total_amount")
    private BigDecimal payableTotalAmount;

    /**
     * 已支付总金额
     */
    @TableField("paid_total_amount")
    private BigDecimal paidTotalAmount;

    /**
     * 凭证附件
     */
    @TableField("attachment")
    private String attachment;

    /**
     * 交易流水号
     */
    @TableField("sequence_code")
    private String sequenceCode;

    /**
     * 付款时间
     */
    @TableField("pay_time")
    private LocalDateTime payTime;

    /**
     * 审核状态
     */
    @TableField("audit_status")
    private Integer auditStatus;

    /**
     * 付款单状态
     */
    @TableField("pay_order_status")
    private Integer payOrderStatus;

    /**
     * 是否核销
     */
    @TableField("verification_flag")
    private Integer verificationFlag;

    /**
     * 备注
     */
    @TableField("remark")
    private String remark;

    /**
     * 审批流ID
     */
    @TableField("flow_instance_id")
    private Long flowInstanceId;

    /**
     * 创建人ID
     */
    @TableField("create_user_id")
    private Long createUserId;

    /**
     * 创建人姓名
     */
    @TableField("create_user_name")
    private String createUserName;

    /**
     * 创建时间
     */
    @TableField("create_time")
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    @TableField("update_time")
    private LocalDateTime updateTime;
}
