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
 * 自有车-费用列表
 * </p>
 *
 * @author Violet Evergarden
 * @since 2026-11-25
 */
@Getter
@Setter
@ToString
@TableName("t_car_cost_tabulation")
public class CarCostTabulation implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 自有车费用列表ID
     */
    @TableId("tabulation_id")
    private Long tabulationId;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 运单ID
     */
    private Long waybillId;

    /**
     * 自有车模块ID
     */
    private Long moduleId;

    /**
     * 自有车模块类型 1、现金申请 2、油卡充值 3、现金支出 4、油费支出 5、ETC支出 6、尿素支出
     */
    private Byte moduleType;

    /**
     * 金额
     */
    private BigDecimal amount;

    /**
     * 审核状态
     */
    private Byte auditStatus;

    /**
     * 审核备注
     */
    private String auditRemark;

    /**
     * 司机ID
     */
    private Long driverId;

    /**
     * 车辆ID
     */
    private Long vehicleId;

    /**
     * 分类ID
     */
    private Long categoryId;

    /**
     * 油卡ID
     */
    private Long oilCardId;

    /**
     * 创建人类型
     */
    private Byte createUserType;

    /**
     * 创建人类型描述
     */
    private String createUserTypeDesc;

    /**
     * 创建时间
     */
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
