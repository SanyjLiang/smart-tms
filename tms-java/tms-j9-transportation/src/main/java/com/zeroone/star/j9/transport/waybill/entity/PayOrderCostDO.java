package com.zeroone.star.j9.transport.waybill.entity;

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
 * 付款单费用项持久化对象，对应t_pay_order_cost。
 *
 * @author 陈逍遥
 * @since 2026-11-25
 */
@Getter
@Setter
@ToString
@TableName("t_pay_order_cost")
public class PayOrderCostDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /** 付款单费用项主键ID。 */
    @TableId(value = "pay_order_cost_id", type = IdType.ASSIGN_ID)
    private Long payOrderCostId;

    /** 付款单id。 */
    @TableField("pay_order_id")
    private Long payOrderId;

    /** 运单id。 */
    @TableField("waybill_id")
    private Long waybillId;

    /** 运单费用项。 */
    @TableField("waybill_cost_id")
    private Long waybillCostId;

    /** 费用项id。 */
    @TableField("cost_item_id")
    private Long costItemId;

    /** 费用项类型。 */
    @TableField("cost_item_type")
    private Integer costItemType;

    /** 费用项分类。 */
    @TableField("cost_item_category")
    private Integer costItemCategory;

    /** 费用项名称。 */
    @TableField("cost_item_name")
    private String costItemName;

    /** 备注。 */
    @TableField("remark")
    private String remark;

    /** 应付金额。 */
    @TableField("cost_amount")
    private BigDecimal costAmount;

    /** 创建时间。 */
    @TableField("create_time")
    private LocalDateTime createTime;

    /** 更新时间。 */
    @TableField("update_time")
    private LocalDateTime updateTime;
}
