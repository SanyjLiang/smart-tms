package com.zeroone.star.bizoffice.entity.performance;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.io.Serial;
import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：员工业绩目标
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 友人帐
 * @version 1.0.0
 */
@Getter
@Setter
@TableName("t_employee_sales_target")
public class EmployeeSalesTargetDO implements Serializable {

    @Serial
    private static final long serialVersionUID = 1L;

    /**
     * 业绩目标ID
     */
    @TableId(value = "target_id", type = IdType.ASSIGN_ID)
    private Long targetId;

    /**
     * 企业ID
     */
    private Long enterpriseId;

    /**
     * 员工ID
     */
    private Long employeeId;

    /**
     * 年份（MySQL 关键字，需反引号）
     */
    @TableField("`year`")
    private Integer year;

    /**
     * 月份（MySQL 关键字，需反引号）
     */
    @TableField("`month`")
    private Integer month;

    /**
     * 业绩目标金额
     */
    private BigDecimal target;

    /**
     * 备注
     */
    private String remark;

    /**
     * 更新人
     */
    private String updateName;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;
}
