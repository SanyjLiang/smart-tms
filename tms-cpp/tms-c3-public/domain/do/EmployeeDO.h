#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: VerdandiSkuld(Kugelblize)
 @Date: 2026/11/25 02:17:00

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
#ifndef _EMPLOYEE_DO_
#define _EMPLOYEE_DO_

#include <cstdint>
#include "DoInclude.h"

/**
 * Data object of the t_employee table, the employee dictionary shared by the
 * public service and the platform service.
 * The login password is kept in the model because the table owns the column,
 * but it must never be exposed to the API layer.
 */
class EmployeeDO : public BaseDO
{
    // Employee id, primary key
    MYSQL_SYNTHESIZE(uint64_t, employeeId, EmployeeId);
    // Login account
    MYSQL_SYNTHESIZE(std::string, loginName, LoginName);
    // Encrypted login password, internal use only
    MYSQL_SYNTHESIZE(std::string, loginPwd, LoginPwd);
    // Employee real name, shown by the data select interface
    MYSQL_SYNTHESIZE(std::string, actualName, ActualName);
    // Gender, 0 male, 1 female, 2 other
    MYSQL_SYNTHESIZE(int, gender, Gender);
    // Mobile phone, nullable in database
    MYSQL_SYNTHESIZE(std::string, phone, Phone);
    // Department id, the department of the employee
    MYSQL_SYNTHESIZE(uint64_t, departmentId, DepartmentId);
    // Enterprise id, the enterprise the employee belongs to
    MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
    // Data scope level of the employee
    MYSQL_SYNTHESIZE(int, dataScopeLevel, DataScopeLevel);
    // Last password change time, datetime in database
    MYSQL_SYNTHESIZE(std::string, lastEditPwdDate, LastEditPwdDate);
    // Disabled flag, 0 no, 1 yes
    MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
    // Leave flag, 0 no, 1 left the company
    MYSQL_SYNTHESIZE(int, leaveFlag, LeaveFlag);
    // Deleted flag, 0 no, 1 yes
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    // Administrator flag, 0 no, 1 super administrator
    MYSQL_SYNTHESIZE(int, administratorFlag, AdministratorFlag);
    // Remark, nullable in database
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    // Update time, datetime in database, format YYYY-MM-DD HH:MM:SS
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    // Create time, datetime in database, format YYYY-MM-DD HH:MM:SS
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    EmployeeDO() : BaseDO("t_employee")
    {
        MYSQL_ADD_FIELD_PK("employee_id", "ull", employeeId);
        MYSQL_ADD_FIELD("login_name", "s", loginName);
        MYSQL_ADD_FIELD("login_pwd", "s", loginPwd);
        MYSQL_ADD_FIELD("actual_name", "s", actualName);
        MYSQL_ADD_FIELD("gender", "i", gender);
        MYSQL_ADD_FIELD("phone", "s", phone);
        MYSQL_ADD_FIELD("department_id", "ull", departmentId);
        MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
        MYSQL_ADD_FIELD("data_scope_level", "i", dataScopeLevel);
        MYSQL_ADD_FIELD("last_edit_pwd_date", "dt", lastEditPwdDate);
        MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
        MYSQL_ADD_FIELD("leave_flag", "i", leaveFlag);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("administrator_flag", "i", administratorFlag);
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<EmployeeDO> PtrEmployeeDO;

#endif // !_EMPLOYEE_DO_
