package com.zeroone.star.j9.transport.waybill.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.math.BigDecimal;
import java.time.LocalDateTime;

/** 收款单与运单的关联及该笔应收金额。 */
@Getter
@Setter
@TableName("t_receive_order_waybill")
public class ReceiveOrderWaybillDO {
    @TableId(value = "receive_waybill_id", type = IdType.ASSIGN_ID)
    private Long receiveWaybillId;

    /** 关联收款单的主键，用于批量查询单号及核销状态。 */
    private Long receiveOrderId;
    /** 关联运单的主键，用于将收款单归入对应列表行。 */
    private Long waybillId;
    /** 当前收款单关联这张运单时记录的应收金额。 */
    private BigDecimal receiveAmount;
    private String remark;
    private LocalDateTime createTime;
    private LocalDateTime updateTime;
}
