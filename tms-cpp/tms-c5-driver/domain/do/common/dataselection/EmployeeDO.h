#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Fengyue
 @Date: 2026/11/25 16:38:39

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
#include <cstdint>
#include "../../DoInclude.h"

/**
 * Employee data object, mapped to table t_employee.
 */
class EmployeeDO : public BaseDO
{
	// Primary key, Employee id
	MYSQL_SYNTHESIZE(int64_t, employeeId, EmployeeId);
	// Login name
	MYSQL_SYNTHESIZE(string, loginName, LoginName);
	// Login pwd
	MYSQL_SYNTHESIZE(string, loginPwd, LoginPwd);
	// Actual name
	MYSQL_SYNTHESIZE(string, actualName, ActualName);
	// Gender
	MYSQL_SYNTHESIZE(bool, gender, Gender);
	// Phone
	MYSQL_SYNTHESIZE(string, phone, Phone);
	// Department id
	MYSQL_SYNTHESIZE(int64_t, departmentId, DepartmentId);
	// Enterprise id
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
	// Data scope level
	MYSQL_SYNTHESIZE(int, dataScopeLevel, DataScopeLevel);
	// Last edit pwd date
	MYSQL_SYNTHESIZE(string, lastEditPwdDate, LastEditPwdDate);
	// Disabled flag
	MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
	// Leave flag
	MYSQL_SYNTHESIZE(int, leaveFlag, LeaveFlag);
	// Deleted flag
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// Administrator flag
	MYSQL_SYNTHESIZE(int, administratorFlag, AdministratorFlag);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	EmployeeDO() : BaseDO("t_employee")
	{
		MYSQL_ADD_FIELD_PK("employee_id", "ll", employeeId);
		MYSQL_ADD_FIELD("login_name", "s", loginName);
		MYSQL_ADD_FIELD("login_pwd", "s", loginPwd);
		MYSQL_ADD_FIELD("actual_name", "s", actualName);
		MYSQL_ADD_FIELD("gender", "b", gender);
		MYSQL_ADD_FIELD_NULLABLE("phone", "s", phone, true);
		MYSQL_ADD_FIELD("department_id", "ll", departmentId);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
		MYSQL_ADD_FIELD("data_scope_level", "i", dataScopeLevel);
		MYSQL_ADD_FIELD("last_edit_pwd_date", "dt", lastEditPwdDate);
		MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
		MYSQL_ADD_FIELD("leave_flag", "i", leaveFlag);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("administrator_flag", "i", administratorFlag);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<EmployeeDO> PtrEmployeeDO;

#endif // !_EMPLOYEE_DO_H_
