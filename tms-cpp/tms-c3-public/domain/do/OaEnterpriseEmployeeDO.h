#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lixiangwan
 @Date: 2026/11/23 19:30:00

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
#ifndef _OA_ENTERPRISE_EMPLOYEE_DO_
#define _OA_ENTERPRISE_EMPLOYEE_DO_

#include "DoInclude.h"

/**
 * OA enterprise employee relation data object, maps table t_oa_enterprise_employee.
 */
class OaEnterpriseEmployeeDO : public BaseDO
{
	// Primary key, bigint
	MYSQL_SYNTHESIZE(uint64_t, enterpriseEmployeeId, EnterpriseEmployeeId);
	// Enterprise id, varchar(100)
	MYSQL_SYNTHESIZE(string, enterpriseId, EnterpriseId);
	// Employee id, varchar(100)
	MYSQL_SYNTHESIZE(string, employeeId, EmployeeId);
	// Update time, datetime
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time, datetime
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	OaEnterpriseEmployeeDO() : BaseDO("t_oa_enterprise_employee")
	{
		MYSQL_ADD_FIELD_PK("enterprise_employee_id", "ull", enterpriseEmployeeId);
		MYSQL_ADD_FIELD("enterprise_id", "s", enterpriseId);
		MYSQL_ADD_FIELD("employee_id", "s", employeeId);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<OaEnterpriseEmployeeDO> PtrOaEnterpriseEmployeeDO;

#endif // !_OA_ENTERPRISE_EMPLOYEE_DO_
