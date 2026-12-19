#pragma once

#ifndef _EMPLOYEE_DO_H_
#define _EMPLOYEE_DO_H_

#include "../DoInclude.h"
#include <cstdint>

class EmployeeDO : public BaseDO
{
    
    MYSQL_SYNTHESIZE(uint64_t, employeeId, EmployeeId);
  
    MYSQL_SYNTHESIZE(std::string, loginName, LoginName);
    
    MYSQL_SYNTHESIZE(std::string, loginPwd, LoginPwd);
    
    MYSQL_SYNTHESIZE(std::string, actualName, ActualName);
   
    MYSQL_SYNTHESIZE(int32_t, gender, Gender);
    
    MYSQL_SYNTHESIZE(std::string, phone, Phone);
    
    MYSQL_SYNTHESIZE(uint64_t, departmentId, DepartmentId);
   
    MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
    
    MYSQL_SYNTHESIZE(int32_t, dataScopeLevel, DataScopeLevel);
    
    MYSQL_SYNTHESIZE(std::string, lastEditPwdDate, LastEditPwdDate);
    
    MYSQL_SYNTHESIZE(uint32_t, disabledFlag, DisabledFlag);
    
    MYSQL_SYNTHESIZE(uint32_t, leaveFlag, LeaveFlag);
    
    MYSQL_SYNTHESIZE(uint32_t, deletedFlag, DeletedFlag);
    
    MYSQL_SYNTHESIZE(int32_t, administratorFlag, AdministratorFlag);
    
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    
    MYSQL_SYNTHESIZE(std::string, departmentName, DepartmentName);

public:
    EmployeeDO() : BaseDO("t_employee")
    {
        MYSQL_ADD_FIELD_PK("employee_id", "ull", employeeId);
        MYSQL_ADD_FIELD("login_name", "s", loginName);
        MYSQL_ADD_FIELD("login_pwd", "s", loginPwd);
        MYSQL_ADD_FIELD("actual_name", "s", actualName);
        MYSQL_ADD_FIELD("gender", "i", gender);
        MYSQL_ADD_FIELD_NULLABLE("phone", "s", phone, true);
        MYSQL_ADD_FIELD("department_id", "ull", departmentId);
        MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
        MYSQL_ADD_FIELD("data_scope_level", "i", dataScopeLevel);
        MYSQL_ADD_FIELD("last_edit_pwd_date", "dt", lastEditPwdDate);
        MYSQL_ADD_FIELD("disabled_flag", "ui", disabledFlag);
        MYSQL_ADD_FIELD("leave_flag", "ui", leaveFlag);
        MYSQL_ADD_FIELD("deleted_flag", "ui", deletedFlag);
        MYSQL_ADD_FIELD("administrator_flag", "i", administratorFlag);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        
    }
};

typedef std::shared_ptr<EmployeeDO> PtrEmployeeDO;

#endif 
