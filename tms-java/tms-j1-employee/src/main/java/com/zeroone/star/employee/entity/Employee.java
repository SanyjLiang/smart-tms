package com.zeroone.star.employee.entity;

import com.baomidou.mybatisplus.annotation.*;

import java.time.LocalDateTime;
import lombok.Data;

/**
 * 员工表
 * @TableName t_employee
 */
@TableName(value ="t_employee")
@Data
public class Employee {
    /**
     * 主键
     */
    @TableId(value = "employee_id", type = IdType.ASSIGN_ID)
    private Long employeeId;

    /**
     * 登录帐号
     */
    private String loginName;

    /**
     * 登录密码
     */
    private String loginPwd;

    /**
     * 员工名称
     */
    private String actualName;

    /**
     * 性别
     */
    private Integer gender;

    /**
     * 手机号码
     */
    private String phone;

    /**
     * 部门id
     */
    private Long departmentId;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 数据范围等级
     */
    private Integer dataScopeLevel;

    /**
     * 上次修改密码时间
     */
    private LocalDateTime lastEditPwdDate;

    /**
     * 是否被禁用 0否1是
     */
    private Integer disabledFlag;

    /**
     * 离职状态 0否1是
     */
    private Integer leaveFlag;

    /**
     * 是否删除0否 1是
     */
    @TableLogic(value = "0", delval = "1")
    private Integer deletedFlag;

    /**
     * 是否为超级管理员: 0 不是，1是
     */
    private Integer administratorFlag;

    /**
     * 备注
     */
    private String remark;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;

    @Override
    public boolean equals(Object that) {
        if (this == that) {
            return true;
        }
        if (that == null) {
            return false;
        }
        if (getClass() != that.getClass()) {
            return false;
        }
        Employee other = (Employee) that;
        return (this.getEmployeeId() == null ? other.getEmployeeId() == null : this.getEmployeeId().equals(other.getEmployeeId()))
            && (this.getLoginName() == null ? other.getLoginName() == null : this.getLoginName().equals(other.getLoginName()))
            && (this.getLoginPwd() == null ? other.getLoginPwd() == null : this.getLoginPwd().equals(other.getLoginPwd()))
            && (this.getActualName() == null ? other.getActualName() == null : this.getActualName().equals(other.getActualName()))
            && (this.getGender() == null ? other.getGender() == null : this.getGender().equals(other.getGender()))
            && (this.getPhone() == null ? other.getPhone() == null : this.getPhone().equals(other.getPhone()))
            && (this.getDepartmentId() == null ? other.getDepartmentId() == null : this.getDepartmentId().equals(other.getDepartmentId()))
            && (this.getEnterpriseId() == null ? other.getEnterpriseId() == null : this.getEnterpriseId().equals(other.getEnterpriseId()))
            && (this.getDataScopeLevel() == null ? other.getDataScopeLevel() == null : this.getDataScopeLevel().equals(other.getDataScopeLevel()))
            && (this.getLastEditPwdDate() == null ? other.getLastEditPwdDate() == null : this.getLastEditPwdDate().equals(other.getLastEditPwdDate()))
            && (this.getDisabledFlag() == null ? other.getDisabledFlag() == null : this.getDisabledFlag().equals(other.getDisabledFlag()))
            && (this.getLeaveFlag() == null ? other.getLeaveFlag() == null : this.getLeaveFlag().equals(other.getLeaveFlag()))
            && (this.getDeletedFlag() == null ? other.getDeletedFlag() == null : this.getDeletedFlag().equals(other.getDeletedFlag()))
            && (this.getAdministratorFlag() == null ? other.getAdministratorFlag() == null : this.getAdministratorFlag().equals(other.getAdministratorFlag()))
            && (this.getRemark() == null ? other.getRemark() == null : this.getRemark().equals(other.getRemark()))
            && (this.getUpdateTime() == null ? other.getUpdateTime() == null : this.getUpdateTime().equals(other.getUpdateTime()))
            && (this.getCreateTime() == null ? other.getCreateTime() == null : this.getCreateTime().equals(other.getCreateTime()));
    }

    @Override
    public int hashCode() {
        final int prime = 31;
        int result = 1;
        result = prime * result + ((getEmployeeId() == null) ? 0 : getEmployeeId().hashCode());
        result = prime * result + ((getLoginName() == null) ? 0 : getLoginName().hashCode());
        result = prime * result + ((getLoginPwd() == null) ? 0 : getLoginPwd().hashCode());
        result = prime * result + ((getActualName() == null) ? 0 : getActualName().hashCode());
        result = prime * result + ((getGender() == null) ? 0 : getGender().hashCode());
        result = prime * result + ((getPhone() == null) ? 0 : getPhone().hashCode());
        result = prime * result + ((getDepartmentId() == null) ? 0 : getDepartmentId().hashCode());
        result = prime * result + ((getEnterpriseId() == null) ? 0 : getEnterpriseId().hashCode());
        result = prime * result + ((getDataScopeLevel() == null) ? 0 : getDataScopeLevel().hashCode());
        result = prime * result + ((getLastEditPwdDate() == null) ? 0 : getLastEditPwdDate().hashCode());
        result = prime * result + ((getDisabledFlag() == null) ? 0 : getDisabledFlag().hashCode());
        result = prime * result + ((getLeaveFlag() == null) ? 0 : getLeaveFlag().hashCode());
        result = prime * result + ((getDeletedFlag() == null) ? 0 : getDeletedFlag().hashCode());
        result = prime * result + ((getAdministratorFlag() == null) ? 0 : getAdministratorFlag().hashCode());
        result = prime * result + ((getRemark() == null) ? 0 : getRemark().hashCode());
        result = prime * result + ((getUpdateTime() == null) ? 0 : getUpdateTime().hashCode());
        result = prime * result + ((getCreateTime() == null) ? 0 : getCreateTime().hashCode());
        return result;
    }

    @Override
    public String toString() {
        StringBuilder sb = new StringBuilder();
        sb.append(getClass().getSimpleName());
        sb.append(" [");
        sb.append("Hash = ").append(hashCode());
        sb.append(", employeeId=").append(employeeId);
        sb.append(", loginName=").append(loginName);
        sb.append(", loginPwd=").append(loginPwd);
        sb.append(", actualName=").append(actualName);
        sb.append(", gender=").append(gender);
        sb.append(", phone=").append(phone);
        sb.append(", departmentId=").append(departmentId);
        sb.append(", enterpriseId=").append(enterpriseId);
        sb.append(", dataScopeLevel=").append(dataScopeLevel);
        sb.append(", lastEditPwdDate=").append(lastEditPwdDate);
        sb.append(", disabledFlag=").append(disabledFlag);
        sb.append(", leaveFlag=").append(leaveFlag);
        sb.append(", deletedFlag=").append(deletedFlag);
        sb.append(", administratorFlag=").append(administratorFlag);
        sb.append(", remark=").append(remark);
        sb.append(", updateTime=").append(updateTime);
        sb.append(", createTime=").append(createTime);
        sb.append("]");
        return sb.toString();
    }
}