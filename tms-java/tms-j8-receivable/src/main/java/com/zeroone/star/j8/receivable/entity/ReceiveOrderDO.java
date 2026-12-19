package com.zeroone.star.j8.receivable.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：收款单表（t_receive_order）数据对象，仅映射开票业务需要的字段
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Java组
 * @version 1.0.0
 */
@Data
@TableName("t_receive_order")
public class ReceiveOrderDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /** 收款单ID */
    @TableId(value = "receive_order_id", type = IdType.INPUT)
    private Long receiveOrderId;

    /** 收款单号 */
    private String receiveOrderNumber;

    /** 货主ID */
    private Long shipperId;

    /** 是否需要开票：1 是，0 否 */
    private Integer makeInvoiceFlag;

    /** 总金额 */
    private BigDecimal totalAmount;

    /** 税点 */
    private BigDecimal taxPoint;

    /** 开票状态：1 未开票，2 已开票 */
    private Integer invoiceStatus;

    /** 核算状态：1 待核算，2 已核算，3 已作废 */
    private Integer checkStatus;

    /** 核销状态：0 未核销，1 已核销 */
    private Integer verificationFlag;

    /** 删除状态：0 正常，1 已删除 */
    private Integer deletedFlag;

    /** 创建时间 */
    private LocalDateTime createTime;

    /** 更新时间 */
    private LocalDateTime updateTime;
}
