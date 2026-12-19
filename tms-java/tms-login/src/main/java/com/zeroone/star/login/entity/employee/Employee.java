package com.zeroone.star.login.entity.employee;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 员工实体，对应 t_employee 表。
 */
@Data
@TableName("t_employee")
public class Employee implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "employee_id", type = IdType.INPUT)
    private Long employeeId;
    private String loginName;
    private String loginPwd;
    private String actualName;
    private Integer gender;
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
