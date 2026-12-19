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
 * 运单货物表
 * </p>
 *
 * @author AiShuiJiao
 * @since 2026-11-25
 */
@Getter
@Setter
@ToString
@TableName("`t_waybill_goods`")
public class WaybillGoodsDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /** 主键。 */
    @TableId(type = IdType.ASSIGN_ID)
    private Long waybillGoodsId;

    /** 运单ID。 */
    private Long waybillId;

    /** 订单ID。 */
    private Long orderId;

    /** 订单货物项ID，对应订单货物明细。 */
    private Long orderGoodsId;

    /** 货物类型字典编码。 */
    private String goodsType;

    /** 货物名称。 */
    private String goodsName;

    /** 货物量，精度三位小数。 */
    private BigDecimal goodsQuantity;

    /** 货物单位编码：10车、20箱、30件、40吨。 */
    private Integer goodsUnit;

    /** 备注。 */
    private String remark;

    /** 创建时间。 */
    private LocalDateTime createTime;

    /** 更新时间。 */
    private LocalDateTime updateTime;
}
