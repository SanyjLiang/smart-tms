package com.zeroone.star.oilcard.entity;

import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.math.BigDecimal;

@Data
@TableName("t_oil_card")
public class OilCardDO {

    @TableId("oil_card_id")
    private Long oilCardId;
    private Long masterOilCardId;
    private Long enterpriseId;
    private Integer type;
    private Integer disabledFlag;
    private Integer deletedFlag;
    private BigDecimal preRechargeAmount;
    private BigDecimal balance;

}
