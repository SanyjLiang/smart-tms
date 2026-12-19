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
#ifndef _BUSINESS_TYPE_DO_H_
#define _BUSINESS_TYPE_DO_H_

#include "../DoInclude.h"

/**
 * Business type data object, maps to table t_material_business_type.
 * Supplies the options of the business type lookup interface.
 */
class BusinessTypeDO : public BaseDO
{
	// Business type ID
	MYSQL_SYNTHESIZE(uint64_t, businessTypeId, BusinessTypeId);
	// Business type name
	MYSQL_SYNTHESIZE(string, businessTypeName, BusinessTypeName);
	// Business type code
	MYSQL_SYNTHESIZE(string, businessTypeCode, BusinessTypeCode);
	// Enterprise ID
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// Trip type, 1 outbound, 2 inbound, 3 short haul
	MYSQL_SYNTHESIZE(int, tripType, TripType);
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
	BusinessTypeDO() : BaseDO("t_material_business_type")
	{
		MYSQL_ADD_FIELD_PK("business_type_id", "ull", businessTypeId);
		MYSQL_ADD_FIELD("business_type_name", "s", businessTypeName);
		MYSQL_ADD_FIELD("business_type_code", "s", businessTypeCode);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ull", enterpriseId, true);
		MYSQL_ADD_FIELD("trip_type", "i", tripType);
		MYSQL_ADD_FIELD("default_flag", "i", defaultFlag);
		MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
	}
};

// Smart pointer alias for convenient use
typedef std::shared_ptr<BusinessTypeDO> PtrBusinessTypeDO;

#endif // !_BUSINESS_TYPE_DO_H_
