package com.zeroone.star.j9.transport.waybill.entity;

import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.time.LocalDateTime;

/**
 * 员工表数据对象。
 */
@Getter
@Setter
@TableName("t_employee")
public class EmployeeDO {
    @TableId("employee_id")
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
    private Boolean disabledFlag;
    private Boolean leaveFlag;
    private Boolean deletedFlag;
    private Boolean administratorFlag;
    private String remark;
    private LocalDateTime updateTime;
    private LocalDateTime createTime;
}
