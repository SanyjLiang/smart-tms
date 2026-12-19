package com.zeroone.star.j8.transitcost.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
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
 * 鑷湁杞?娌硅垂鏀嚭
 * </p>
 *
 * @author Violet Evergarden
 * @since 2026-11-25
 */
@Getter
@Setter
@ToString
@TableName("t_car_cost_oil_pay")
public class CarCostOilPay implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 娌硅垂鏀嚭ID
     */
    @TableId("oil_pay_id")
    private Long oilPayId;

    /**
     * 浼佷笟id
     */
    private Long enterpriseId;

    /**
     * 杩愬崟ID
     */
    private Long waybillId;

    /**
     * 鍙告満ID
     */
    private Long driverId;

    /**
     * 杞﹁締ID
     */
    private Long vehicleId;

    /**
     * 娌瑰崱ID
     */
    private Long oilCardId;

    /**
     * 鐕冩枡绫诲瀷
     */
    private Long fuelType;

    /**
     * 鍒嗙被ID
     */
    private Long categoryId;

    /**
     * 璐圭敤绫诲瀷
     */
    private Byte costType;

    /**
     * 鍒嗙被鍚嶅瓧
     */
    private String categoryName;

    /**
     * 鏀粯鏂瑰紡
     */
    private Integer payMode;

    /**
     * 鏀嚭閲戦
     */
    private BigDecimal amount;

    /**
     * 鍗囨暟
     */
    private BigDecimal oilConsumption;

    /**
     * 闄勪欢
     */
    private String attachment;

    /**
     * 澶囨敞
     */
    private String remark;

    /**
     * 瀹℃牳鐘舵€?
     */
    private Byte auditStatus;

    /**
     * 瀹℃牳澶囨敞
     */
    private String auditRemark;

    /**
     * 鍒涘缓浜?
     */
    private Long createUserId;

    /**
     * 鍒涘缓浜哄悕瀛?
     */
    private String createUserName;

    /**
     * 鍒涘缓浜虹被鍨?
     */
    private Byte createUserType;

    /**
     * 鍒涘缓浜虹被鍨嬫弿杩?
     */
    private String createUserTypeDesc;

    /**
     * 鍒涘缓鏃堕棿
     */
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    /**
     * 鏇存柊鏃堕棿
     */
    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
