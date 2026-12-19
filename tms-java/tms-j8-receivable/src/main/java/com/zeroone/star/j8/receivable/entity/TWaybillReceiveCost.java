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
 * 运单-应收费用
 * </p>
 *
 * @author Featherwit022
 * @since 2026-11-23
 */
@Getter
@Setter
@ToString
@TableName("t_waybill_receive_cost")
public class TWaybillReceiveCost implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 主键
     */
    @TableId(value = "waybill_receive_cost_id", type = IdType.ASSIGN_ID)
    private Long waybillReceiveCostId;

    /**
     * 运单id
     */
    private Long waybillId;

    /**
     * 费用项id
     */
    private Long costItemId;

    /**
     * 费用项类型
     */
    private Byte costItemType;

    /**
     * 费用项分类
     */
    private Byte costItemCategory;

    /**
     * 费用项名称
     */
    private String costItemName;

    /**
     * 费用
     */
    private BigDecimal costAmount;

    /**
     * 备注
     */
    private String remark;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
