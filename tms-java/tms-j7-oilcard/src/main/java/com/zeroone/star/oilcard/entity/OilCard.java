package com.zeroone.star.oilcard.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：油卡实体（对应表 t_oil_card）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author jiuwei
 * @version 1.0.0
 */
@Getter
@Setter
@TableName("t_oil_card")
public class OilCard implements Serializable {

    private static final long serialVersionUID = 1L;

    /** 油卡ID */
    @TableId(value = "oil_card_id", type = IdType.AUTO)
    private Long oilCardId;

    /** 主卡ID（0=本卡是主卡，>0=所属主卡） */
    private Long masterOilCardId;

    /** 油卡号 */
    private String oilCardNo;

    /** 所属公司 */
    private Long enterpriseId;

    /** 类型 1主卡 2副卡 */
    private Integer type;

    /** 燃料类型 */
    private Integer fuelType;

    /** 品牌 */
    private String brand;

    /** 用途 */
    private String purpose;

    /** 领卡人 */
    private Long receiveUserId;

    /** 持卡司机 */
    private Long useDriverId;

    /** 持卡车 */
    private Long useVehicleId;

    /** 持卡时间 */
    private LocalDateTime useTime;

    /** 期初余额 */
    private BigDecimal beginBalance;

    /** 当前余额 */
    private BigDecimal balance;

    /** 待分配金额 */
    private BigDecimal preDistributionBalance;

    /** 计划充值金额 */
    private BigDecimal preRechargeAmount;

    /** 密码 */
    private String password;

    /** 备注 */
    private String remark;

    /** 是否定点加油 */
    private Boolean fixedPointFlag;

    /** 禁用状态：false启用 true禁用 */
    private Boolean disabledFlag;

    /** 逻辑删除：false正常 true删除 */
    @TableLogic
    private Boolean deletedFlag;

    /** 创建人ID */
    private Long createUserId;

    /** 创建人 */
    private String createUserName;

    /** 更新时间 */
    private LocalDateTime updateTime;

    /** 创建时间 */
    private LocalDateTime createTime;
}
