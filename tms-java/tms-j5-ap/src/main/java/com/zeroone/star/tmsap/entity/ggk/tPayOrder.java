package com.zeroone.star.tmsap.entity.ggk;

import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

@Data
@TableName("t_pay_order")
public class tPayOrder {
@TableId("pay_order_id")
  private String payOrderId;
  private int payOrderStatus;
}
