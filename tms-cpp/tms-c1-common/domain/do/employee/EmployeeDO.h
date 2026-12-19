#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
 @Date: 2026/11/24

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef _EMPLOYEE_DO_H_
#define _EMPLOYEE_DO_H_

#include "../DoInclude.h"
#include <cstdint>

// Maps every column of t_employee; unset pointers represent unassigned values.
class EmployeeDO : public BaseDO
{
    MYSQL_SYNTHESIZE(int64_t, employeeId, EmployeeId);
    MYSQL_SYNTHESIZE(std::string, loginName, LoginName);
    MYSQL_SYNTHESIZE(std::string, loginPwd, LoginPwd);
    MYSQL_SYNTHESIZE(std::string, actualName, ActualName);
    MYSQL_SYNTHESIZE(std::int32_t, gender, Gender);
    MYSQL_SYNTHESIZE(std::string, phone, Phone);
    MYSQL_SYNTHESIZE(int64_t, departmentId, DepartmentId);
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(std::int32_t, dataScopeLevel, DataScopeLevel);
    MYSQL_SYNTHESIZE(std::string, lastEditPwdDate, LastEditPwdDate);
    MYSQL_SYNTHESIZE(std::uint32_t, disabledFlag, DisabledFlag);
    MYSQL_SYNTHESIZE(std::uint32_t, leaveFlag, LeaveFlag);
    MYSQL_SYNTHESIZE(std::uint32_t, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(std::int32_t, administratorFlag, AdministratorFlag);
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
};

typedef std::shared_ptr<EmployeeDO> PtrEmployeeDO;

#endif // _EMPLOYEE_DO_H_
