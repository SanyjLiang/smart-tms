package com.zeroone.star.j8.receivable.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.IdType;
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
 * 运单
 * </p>
 *
 * @author Featherwit022
 * @since 2026-11-23
 */
@Getter
@Setter
@ToString
@TableName("t_waybill")
public class TWaybill implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 运单唯一ID
     */
    @TableId(value = "waybill_id", type = IdType.ASSIGN_ID)
    private Long waybillId;

    /**
     * 运单号
     */
    private String waybillNumber;

    /**
     * 是否分段运输
     */
    private Byte splitTransportFlag;

    /**
     * 订单id
     */
    private Long orderId;

    /**
     * 货主id
     */
    private Long shipperId;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 运单类型 1普通 2网路 3安联
     */
    private Byte orderType;

    /**
     * 税点
     */
    private BigDecimal taxPoint;

    /**
     * 网路货运企业id
     */
    private Long nftEnterpriseId;

    /**
     * 铅封
     */
    private String leadSealNumber;

    /**
     * 集装箱号
     */
    private String containerNumber;

    /**
     * 运单状态 10待接单 20运输中 30运输完成 50作废
     */
    private Integer waybillStatus;

    /**
     * 审核状态
     */
    private Integer auditStatus;

    /**
     * 结算类型 10司机 20车队
     */
    private Byte settleType;

    /**
     * 结算方式 10到付 20月结
     */
    private Byte settleMode;

    /**
     * 司机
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
     * 是否提交应收核算
     */
    private Byte submitReceiveFlag;

    /**
     * 应收总金额
     */
    private BigDecimal receiveAmount;

    /**
     * 应付总金额
     */
    private BigDecimal payableAmount;

    /**
     * 工资
     */
    private BigDecimal salaryAmount;

    /**
     * 车辆费用
     */
    private BigDecimal carCostAmount;

    /**
     * 已支付金额
     */
    private BigDecimal paidAmount;

    /**
     * 利润金额
     */
    private BigDecimal profitAmount;

    /**
     * 应付现金金额
     */
    private BigDecimal payableCashAmount;

    /**
     * 现金付款状态
     */
    private Byte cashPayStatus;

    /**
     * 应付油卡金额
     */
    private BigDecimal payableOilCardAmount;

    /**
     * 油卡付款状态
     */
    private Byte oilCardPayStatus;

    /**
     * 付款状态
     */
    private Byte payStatus;

    /**
     * 备注
     */
    private String remark;

    /**
     * 发货时间
     */
    private LocalDateTime deliverGoodsTime;

    /**
     * 收货时间
     */
    private LocalDateTime receiveGoodsTime;

    /**
     * 装货磅单重量
     */
    private BigDecimal loadPoundListQuantity;

    /**
     * 卸货磅单重量
     */
    private BigDecimal unloadPoundListQuantity;

    /**
     * 签收磅单重量
     */
    private BigDecimal signPoundListQuantity;

    /**
     * 装/卸货时间
     */
    private LocalDateTime loadTime;

    /**
     * 卸货时间
     */
    private LocalDateTime unloadTime;

    /**
     * 完成时间
     */
    private LocalDateTime completeTime;

    /**
     * 路线名字
     */
    private String routeName;

    /**
     * 运输距离
     */
    private Long distance;

    /**
     * 回单
     */
    private String receiptAttachment;

    /**
     * 派车单
     */
    private String truckOrderAttachment;

    /**
     * 业务日期，账单月份
     */
    private LocalDateTime businessDate;

    /**
     * 运输方式 10长途 20短驳内部 30短驳外部
     */
    private Integer transportMode;

    /**
     * 流程实例id
     */
    private Long flowInstanceId;

    /**
     * 创建人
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
