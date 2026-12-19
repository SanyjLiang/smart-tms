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
 * 自有车-基本信息
 * </p>
 *
 * @author ying
 * @since 2026-11-25
 */
@Getter
@Setter
@ToString
@TableName("t_car_cost_basic_info")
public class TCarCostBasicInfo implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 自有车基本信息ID
     */
    @TableId("basic_info_id")
    private Long basicInfoId;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 运单ID
     */
    private Long waybillId;

    /**
     * 高速里程
     */
    private BigDecimal highSpeedMileage;

    /**
     * 低速里程
     */
    private BigDecimal lowSpeedMileage;

    /**
     * GPS里程
     */
    private BigDecimal gpsMileage;

    /**
     * 用油量-升数
     */
    private BigDecimal oilConsumption;

    /**
     * 工资板块-提成工资
     */
    private BigDecimal commissionSalary;

    /**
     * 工资板块-基本工资
     */
    private BigDecimal basicSalary;

    /**
     * 工资板块-补助
     */
    private BigDecimal allowance;

    /**
     * 工资板块-出勤天数
     */
    private Short attendanceDays;

    /**
     * 合计
     */
    private BigDecimal salaryTotal;

    /**
     * 确认状态
     */
    private Byte confirmFlag;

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
