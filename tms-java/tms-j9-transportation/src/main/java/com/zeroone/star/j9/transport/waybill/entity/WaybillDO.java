package com.zeroone.star.j9.transport.waybill.entity;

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
 * 运单表
 * </p>
 *
 * @author AiShuiJiao
 * @since 2026-11-25
 */
@Getter
@Setter
@ToString
@TableName("`t_waybill`")
public class WaybillDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /** 运单唯一ID。 */
    @TableId(type = IdType.ASSIGN_ID)
    private Long waybillId;

    /** 运单号。 */
    private String waybillNumber;

    /** 是否分段运输。 */
    private Boolean splitTransportFlag;

    /** 订单ID。 */
    private Long orderId;

    /** 货主ID。 */
    private Long shipperId;

    /** 企业ID。 */
    private Long enterpriseId;

    /** 运单类型编码：1普通、2网络、3安联。 */
    private Integer orderType;

    /** 税点，业务按百分比表示。 */
    private BigDecimal taxPoint;

    /** 网络货运企业ID。 */
    private Long nftEnterpriseId;

    /** 铅封。 */
    private String leadSealNumber;

    /** 集装箱号。 */
    private String containerNumber;

    /** 运单状态编码：10待接单、20运输中、30运输完成、50作废。 */
    private Integer waybillStatus;

    /** 审核状态编码。 */
    private Integer auditStatus;

    /** 结算类型编码：10司机、20车队。 */
    private Integer settleType;

    /** 结算方式编码：10到付、20月结。 */
    private Integer settleMode;

    /** 司机ID。 */
    private Long driverId;

    /** 车辆ID。 */
    private Long vehicleId;

    /** 车队ID。 */
    private Long fleetId;

    /** 是否提交应收核算。 */
    private Boolean submitReceiveFlag;

    /** 应收总金额。 */
    private BigDecimal receiveAmount;

    /** 应付总金额。 */
    private BigDecimal payableAmount;

    /** 工资。 */
    private BigDecimal salaryAmount;

    /** 车辆费用。 */
    private BigDecimal carCostAmount;

    /** 已支付金额。 */
    private BigDecimal paidAmount;

    /** 利润金额。 */
    private BigDecimal profitAmount;

    /** 应付现金金额。 */
    private BigDecimal payableCashAmount;

    /** 现金付款状态编码。 */
    private Integer cashPayStatus;

    /** 应付油卡金额。 */
    private BigDecimal payableOilCardAmount;

    /** 油卡付款状态编码。 */
    private Integer oilCardPayStatus;

    /** 付款状态编码。 */
    private Integer payStatus;

    /** 备注。 */
    private String remark;

    /** 发货时间。 */
    private LocalDateTime deliverGoodsTime;

    /** 收货时间。 */
    private LocalDateTime receiveGoodsTime;

    /** 装货磅单重量，精度三位小数。 */
    private BigDecimal loadPoundListQuantity;

    /** 卸货磅单重量，精度三位小数。 */
    private BigDecimal unloadPoundListQuantity;

    /** 签收磅单重量，精度三位小数。 */
    private BigDecimal signPoundListQuantity;

    /** 装货时间。 */
    private LocalDateTime loadTime;

    /** 卸货时间。 */
    private LocalDateTime unloadTime;

    /** 完成时间。 */
    private LocalDateTime completeTime;

    /** 路线名称。 */
    private String routeName;

    /** 运输距离，单位公里。 */
    private Long distance;

    /** 回单附件。 */
    private String receiptAttachment;

    /** 派车单附件。 */
    private String truckOrderAttachment;

    /** 业务日期（账单月份）。 */
    private LocalDateTime businessDate;

    /** 运输方式编码：10长途、20短驳内部、30短驳外部。 */
    private Integer transportMode;

    /** 流程实例ID。 */
    private Long flowInstanceId;

    /** 创建人ID。 */
    private Long createUserId;

    /** 创建人名称。 */
    private String createUserName;

    /** 创建时间。 */
    private LocalDateTime createTime;

    /** 更新时间。 */
    private LocalDateTime updateTime;
}
