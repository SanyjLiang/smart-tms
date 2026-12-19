#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Wudaotingfeng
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
#ifndef _DICT_VALUE_DO_H_
#define _DICT_VALUE_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * DictValue data object, mapped to table t_dict_value.
 */
class DictValueDO : public BaseDO
{
	// Primary key, Dict value id
	MYSQL_SYNTHESIZE(int64_t, dictValueId, DictValueId);
	// Dict key id
	MYSQL_SYNTHESIZE(int64_t, dictKeyId, DictKeyId);
	// Value code
	MYSQL_SYNTHESIZE(string, valueCode, ValueCode);
	// Value name
	MYSQL_SYNTHESIZE(string, valueName, ValueName);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Sort
	MYSQL_SYNTHESIZE(int, sort, Sort);
	// Deleted flag
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	DictValueDO() : BaseDO("t_dict_value")
	{
		MYSQL_ADD_FIELD_PK("dict_value_id", "ll", dictValueId);
		MYSQL_ADD_FIELD("dict_key_id", "ll", dictKeyId);
		MYSQL_ADD_FIELD("value_code", "s", valueCode);
		MYSQL_ADD_FIELD("value_name", "s", valueName);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("sort", "i", sort);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<DictValueDO> PtrDictValueDO;

#endif // !_DICT_VALUE_DO_H_
