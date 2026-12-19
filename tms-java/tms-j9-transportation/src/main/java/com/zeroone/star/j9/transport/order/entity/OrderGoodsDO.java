package com.zeroone.star.j9.transport.order.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;
import lombok.Getter;
import lombok.Setter;

/**
 * 订单货物表 t_order_goods 的持久化对象。
 *
 * <p>该表的 order_id 是 varchar，与 t_order.order_id 的 bigint 类型不一致。</p>
 *
 * @author j9
 */
@Getter
@Setter
@TableName("t_order_goods")
public class OrderGoodsDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /** 主键ID。 */
    @TableId(value = "order_goods_id", type = IdType.ASSIGN_ID)
    private Long orderGoodsId;

    /** 订单ID。 */
    private String orderId;

    /** 货物名称。 */
    private String goodsName;

    /** 货物类型分类。 */
    private String goodsType;

    /** 货物量。 */
    private BigDecimal goodsQuantity;

    /** 货物单位。 */
    private Integer goodsUnit;

    /** 备注。 */
    private String remark;

    /** 更新时间。 */
    private LocalDateTime updateTime;

    /** 创建时间。 */
    private LocalDateTime createTime;
}
