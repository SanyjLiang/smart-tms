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
@TableName("t_pay_order_cost")
public class TPayOrderCost implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 费用项id
     */
    @TableId(value = "pay_order_cost_id", type = IdType.ASSIGN_ID)
    private Long payOrderCostId;

    /**
     * 付款单id
     */
    private Long payOrderId;

    /**
     * 运单id
     */
    private Long waybillId;

    /**
     * 运单费用id
     */
    private Long waybillCostId;

    /**
     * 费用项id
     */
    private Long costItemId;

    /**
     * 费用项类型
     */
    private String costItemType;

    /**
     * 费用项分类
     */
    private String costItemCategory;

    /**
     * 费用项名称
     */
    private String costItemName;

    /**
     * 备注
     */
    private String remark;

    /**
     * 应付金额
     */
    private BigDecimal costAmount;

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
