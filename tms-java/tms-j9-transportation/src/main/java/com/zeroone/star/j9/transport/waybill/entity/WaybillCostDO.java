package com.zeroone.star.j9.transport.waybill.entity;

import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * 运单应付费用数据对象
 */
@Getter
@Setter
@TableName("t_waybill_cost")
public class WaybillCostDO {

    /**
     * 运单应付费用主键
     */
    @TableId("waybill_cost_id")
    private Long waybillCostId;

    /**
     * 运单ID
     */
    @TableField("waybill_id")
    private Long waybillId;

    /**
     * 费用项ID
     */
    @TableField("cost_item_id")
    private Long costItemId;

    /**
     * 费用项类型
     */
    @TableField("cost_item_type")
    private Integer costItemType;

    /**
     * 费用项分类
     */
    @TableField("cost_item_category")
    private Integer costItemCategory;

    /**
     * 费用项名称
     */
    @TableField("cost_item_name")
    private String costItemName;

    /**
     * 费用金额
     */
    @TableField("cost_amount")
    private BigDecimal costAmount;

    /**
     * 已支付金额
     */
    @TableField("paid_cost_amount")
    private BigDecimal paidCostAmount;

    /**
     * 备注
     */
    @TableField("remark")
    private String remark;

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
