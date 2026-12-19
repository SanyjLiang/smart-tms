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
 * 收款单-运单费用明细
 * </p>
 *
 * @author Featherwit022
 * @since 2026-11-23
 */
@Getter
@Setter
@ToString
@TableName("t_receive_order_waybill")
public class TReceiveOrderWaybill implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 唯一ID
     */
    @TableId(value = "receive_waybill_id", type = IdType.ASSIGN_ID)
    private Long receiveWaybillId;

    /**
     * 应收帐款ID
     */
    private Long receiveOrderId;

    /**
     * 运单ID
     */
    private Long waybillId;

    /**
     * 费用
     */
    private BigDecimal receiveAmount;

    /**
     * 备注
     */
    private String remark;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
