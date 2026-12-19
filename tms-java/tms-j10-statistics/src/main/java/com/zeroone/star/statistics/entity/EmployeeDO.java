package com.zeroone.star.statistics.entity;

import com.baomidou.mybatisplus.annotation.TableName;
import com.baomidou.mybatisplus.annotation.IdType;
import java.time.LocalDateTime;
import com.baomidou.mybatisplus.annotation.TableId;
import java.io.Serializable;
import lombok.Data;
import lombok.EqualsAndHashCode;
import lombok.experimental.Accessors;

/**
 * <p>
 * 员工表
 * </p>
 *
 * @author xiaohan
 * @since 2026-11-24
 */
@Data
@EqualsAndHashCode(callSuper = false)
@Accessors(chain = true)
@TableName("t_employee")
public class EmployeeDO implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "employee_id", type = IdType.AUTO)
    private Long employeeId;

    private String loginName;

    private String loginPwd;

    private String actualName;

    private Boolean gender;

    private String phone;

    private Long departmentId;

    private Long enterpriseId;

    private Integer dataScopeLevel;

    private LocalDateTime lastEditPwdDate;

    private Integer disabledFlag;

    private Integer leaveFlag;

    private Integer deletedFlag;

    private Integer administratorFlag;

    private String remark;

    private LocalDateTime updateTime;

    private LocalDateTime createTime;


}
