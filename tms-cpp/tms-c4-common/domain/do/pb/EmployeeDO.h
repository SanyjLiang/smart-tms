#pragma once
#ifndef C4_COMMON_EMPLOYEE_DO_H
#define C4_COMMON_EMPLOYEE_DO_H

#include "../DoInclude.h"
#include <cstdint>

class EmployeeDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, employeeId, EmployeeId);
    MYSQL_SYNTHESIZE(std::string, loginName, LoginName);
    MYSQL_SYNTHESIZE(std::string, loginPwd, LoginPwd);
    MYSQL_SYNTHESIZE(std::string, actualName, ActualName);
    MYSQL_SYNTHESIZE(int, gender, Gender);
    MYSQL_SYNTHESIZE(std::string, phone, Phone);
    MYSQL_SYNTHESIZE(std::int64_t, departmentId, DepartmentId);
    MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(int, dataScopeLevel, DataScopeLevel);
    MYSQL_SYNTHESIZE(std::string, lastEditPwdDate, LastEditPwdDate);
    MYSQL_SYNTHESIZE(std::uint32_t, disabledFlag, DisabledFlag);
    MYSQL_SYNTHESIZE(std::uint32_t, leaveFlag, LeaveFlag);
    MYSQL_SYNTHESIZE(std::uint32_t, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(int, administratorFlag, AdministratorFlag);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    EmployeeDO() : BaseDO("t_employee")
    {
        MYSQL_ADD_FIELD_PK("employee_id", "ll", employeeId);
        MYSQL_ADD_FIELD_NULLABLE("login_name", "s", loginName, false);
        MYSQL_ADD_FIELD_NULLABLE("login_pwd", "s", loginPwd, false);
        MYSQL_ADD_FIELD_NULLABLE("actual_name", "s", actualName, false);
        MYSQL_ADD_FIELD_NULLABLE("gender", "i", gender, false);
        MYSQL_ADD_FIELD_NULLABLE("phone", "s", phone, true);
        MYSQL_ADD_FIELD_NULLABLE("department_id", "ll", departmentId, false);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, false);
        MYSQL_ADD_FIELD_NULLABLE("data_scope_level", "i", dataScopeLevel, false);
        MYSQL_ADD_FIELD_NULLABLE("last_edit_pwd_date", "dt", lastEditPwdDate, false);
        MYSQL_ADD_FIELD_NULLABLE("disabled_flag", "ui", disabledFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("leave_flag", "ui", leaveFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "ui", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("administrator_flag", "i", administratorFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }

    EmployeeDO(EmployeeDO&&) = delete;
    EmployeeDO& operator=(EmployeeDO&&) = delete;
};

using PtrEmployeeDO = std::shared_ptr<EmployeeDO>;

#endif // C4_COMMON_EMPLOYEE_DO_H
