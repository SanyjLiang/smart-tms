#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/21 21:50:00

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
#ifndef _CABINET_TYPE_DO_H_
#define _CABINET_TYPE_DO_H_

#include "../DoInclude.h"

/**
 * Cabinet type data object, maps to table t_material_cabinet.
 * Supplies the options of the cabinet type lookup interface.
 */
class CabinetTypeDO : public BaseDO
{
	// Cabinet type ID
	MYSQL_SYNTHESIZE(uint64_t, cabinetId, CabinetId);
	// Cabinet type name, for example 20GP or 40HQ
	MYSQL_SYNTHESIZE(string, cabinetName, CabinetName);
	// Enterprise ID
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// Cabinet tare weight
	MYSQL_SYNTHESIZE(string, tare, Tare);
	// Default flag
	MYSQL_SYNTHESIZE(int, defaultFlag, DefaultFlag);
	// Disabled flag
	MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
	// Deleted flag
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// Creator user ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// Creator user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
	CabinetTypeDO() : BaseDO("t_material_cabinet")
	{
		MYSQL_ADD_FIELD_PK("cabinet_id", "ull", cabinetId);
		MYSQL_ADD_FIELD("cabinet_name", "s", cabinetName);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ull", enterpriseId, true);
		MYSQL_ADD_FIELD("tare", "s", tare);
		MYSQL_ADD_FIELD("default_flag", "i", defaultFlag);
		MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, true);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
	}
};

// Smart pointer alias for convenient use
typedef std::shared_ptr<CabinetTypeDO> PtrCabinetTypeDO;

#endif // !_CABINET_TYPE_DO_H_
