#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/25 21:20:00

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
#ifndef _DICT_VALUE_DO_
#define _DICT_VALUE_DO_

#include "../DoInclude.h"
#include <cstdint>

/**
 * Dictionary value database entity mapped to table t_dict_value.
 */
class DictValueDO : public BaseDO
{
	// Dictionary value ID
	MYSQL_SYNTHESIZE(std::uint64_t, dictValueId, DictValueId);
	// Associated dictionary key ID
	MYSQL_SYNTHESIZE(std::uint64_t, dictKeyId, DictKeyId);
	// Dictionary value code
	MYSQL_SYNTHESIZE(std::string, valueCode, ValueCode);
	// Dictionary value name
	MYSQL_SYNTHESIZE(std::string, valueName, ValueName);
	// Remark
	MYSQL_SYNTHESIZE(std::string, remark, Remark);
	// Display sort order
	MYSQL_SYNTHESIZE(std::int32_t, sort, Sort);
	// Deleted status flag (0: active, 1: deleted)
	MYSQL_SYNTHESIZE(std::int32_t, deletedFlag, DeletedFlag);
	// Last update time
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	// Creation time
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
	DictValueDO() : BaseDO("t_dict_value")
	{
		MYSQL_ADD_FIELD_PK("dict_value_id", "ull", dictValueId);
		MYSQL_ADD_FIELD_NULLABLE("dict_key_id", "ull", dictKeyId, false);
		MYSQL_ADD_FIELD_NULLABLE("value_code", "s", valueCode, false);
		MYSQL_ADD_FIELD_NULLABLE("value_name", "s", valueName, false);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("sort", "i", sort, false);
		MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
	}
};

// Smart pointer alias for DictValueDO
typedef std::shared_ptr<DictValueDO> PtrDictValueDO;

#endif // !_DICT_VALUE_DO_
