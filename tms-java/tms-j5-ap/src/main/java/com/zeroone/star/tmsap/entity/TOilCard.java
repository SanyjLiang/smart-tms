package com.zeroone.star.tmsap.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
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
@TableName("t_oil_card")
public class TOilCard implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "oil_card_id", type = IdType.ASSIGN_ID)
    private Long oilCardId;

    private Long masterOilCardId;
    private String oilCardNo;
    private Long enterpriseId;
    /** 类型：1主卡 2副卡 */
    private Integer type;
    private Integer fuelType;
    private String brand;
    private String purpose;
    private Long receiveUserId;
    /** 持卡人ID（司机ID） */
    private Long useDriverId;
    /** 持卡车ID（车辆ID） */
    private Long useVehicleId;
    /** 持卡时间 */
    private LocalDateTime useTime;
    private BigDecimal beginBalance;
    /** 余额 */
    private BigDecimal balance;
    private BigDecimal preDistributionBalance;
    private BigDecimal preRechargeAmount;
    private String password;
    private String remark;
    private Boolean fixedPointFlag;
    private Boolean disabledFlag;

    @TableLogic
    private Boolean deletedFlag;

    private Long createUserId;
    private String createUserName;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}