#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Li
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
#ifndef _DEPARTMENT_DO_H_
#define _DEPARTMENT_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * Department data object, mapped to table t_department.
 */
class DepartmentDO : public BaseDO
{
	// Primary key, Department id
	MYSQL_SYNTHESIZE(int64_t, departmentId, DepartmentId);
	// Name
	MYSQL_SYNTHESIZE(string, name, Name);
	// Manager id
	MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
	// Parent id
	MYSQL_SYNTHESIZE(int64_t, parentId, ParentId);
	// Enterprise id
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
	// Sort
	MYSQL_SYNTHESIZE(int, sort, Sort);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	DepartmentDO() : BaseDO("t_department")
	{
		MYSQL_ADD_FIELD_PK("department_id", "ll", departmentId);
		MYSQL_ADD_FIELD("name", "s", name);
		MYSQL_ADD_FIELD_NULLABLE("manager_id", "ll", managerId, true);
		MYSQL_ADD_FIELD("parent_id", "ll", parentId);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
		MYSQL_ADD_FIELD("sort", "i", sort);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<DepartmentDO> PtrDepartmentDO;

#endif // !_DEPARTMENT_DO_H_
