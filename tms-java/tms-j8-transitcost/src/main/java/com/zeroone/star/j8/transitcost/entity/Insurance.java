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
import java.time.LocalDate;
import java.time.LocalDateTime;

/**
 * <p>
 * 保险表
 * </p>
 *
 * @author Violet Evergarden
 * @since 2026-11-25
 */
@Getter
@Setter
@ToString
@TableName("t_insurance")
public class Insurance implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 保险ID
     */
    @TableId("insurance_id")
    private Long insuranceId;

    /**
     * 所属企业id
     */
    private Long enterpriseId;

    /**
     * 保单号
     */
    private String policyNumber;

    /**
     * 保险公司代码
     */
    private String insuranceCompanyCode;

    /**
     * 保险类型
     */
    private Integer insuranceType;

    /**
     * 保险对象ID
     */
    private Long moduleId;

    /**
     * 保险对象类型 1车辆 2托架
     */
    private Integer moduleType;

    /**
     * 保险金额
     */
    private BigDecimal insuranceAmount;

    /**
     * 保险单费用
     */
    private BigDecimal policyInsuranceAmount;

    /**
     * 投保时间
     */
    private LocalDate effectDate;

    /**
     * 有效期至
     */
    private LocalDate expireDate;

    /**
     * 附件
     */
    private String attachment;

    /**
     * 登记日期
     */
    private LocalDate enrollDate;

    /**
     * 备注
     */
    private String remark;

    /**
     * 删除状态
     */
    private Boolean deletedFlag;

    /**
     * 创建人ID
     */
    private Long createUserId;

    private String createUserName;

    /**
     * 更新人ID
     */
    private Long updateUserId;

    private String updateUserName;

    /**
     * 更新时间
     */
    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;

    /**
     * 创建时间
     */
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;
}
