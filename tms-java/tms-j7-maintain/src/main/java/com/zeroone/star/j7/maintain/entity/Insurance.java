package com.zeroone.star.j7.maintain.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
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
 * 描述：保险表 实体，对应数据表 t_insurance
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author yuji
 * @version 1.0.0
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
    @TableId(value = "insurance_id", type = IdType.ASSIGN_ID)
    private Long insuranceId;

    /**
     * 所属企业ID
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
     * 保险类型：1商业险，2交强险，3超赔险，4雇主责任险，5车船税，6驾乘险
     */
    private Integer insuranceType;

    /**
     * 保险对象ID
     */
    private Long moduleId;

    /**
     * 保险对象类型：1车辆，2挂车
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
    @TableLogic(value = "0", delval = "1")
    private Boolean deletedFlag;

    /**
     * 创建人ID
     */
    private Long createUserId;

    /**
     * 创建人姓名
     */
    private String createUserName;

    /**
     * 更新人ID
     */
    private Long updateUserId;

    /**
     * 更新人姓名
     */
    private String updateUserName;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;
}
