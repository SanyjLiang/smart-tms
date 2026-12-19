package com.zeroone.star.statistics.entity;

import java.math.BigDecimal;
import com.baomidou.mybatisplus.annotation.TableName;
import com.baomidou.mybatisplus.annotation.IdType;
import java.time.LocalDateTime;
import com.baomidou.mybatisplus.annotation.TableId;
import java.io.Serializable;
import lombok.Data;
import lombok.EqualsAndHashCode;
import lombok.experimental.Accessors;

/**
 * <p>
 * 运单-费用项
 * </p>
 *
 * @author xiaohan
 * @since 2026-12-05
 */
@Data
@EqualsAndHashCode(callSuper = false)
@Accessors(chain = true)
@TableName("t_waybill_cost")
public class WaybillCost implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 主键
     */
    @TableId(value = "waybill_cost_id", type = IdType.AUTO)
    private Long waybillCostId;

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
    private Integer costItemType;

    /**
     * 费用项分类
     */
    private Integer costItemCategory;

    /**
     * 费用项名称
     */
    private String costItemName;

    /**
     * 费用
     */
    private BigDecimal costAmount;

    /**
     * 已支付金额
     */
    private BigDecimal paidCostAmount;

    /**
     * 备注
     */
    private String remark;

    private LocalDateTime createTime;

    private LocalDateTime updateTime;


}
