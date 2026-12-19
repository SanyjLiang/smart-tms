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
#ifndef _DICT_KEY_DO_
#define _DICT_KEY_DO_

#include "../DoInclude.h"
#include <cstdint>

/**
 * Dictionary key database entity mapped to table t_dict_key.
 */
class DictKeyDO : public BaseDO
{
	// Dictionary key ID
	MYSQL_SYNTHESIZE(std::uint64_t, dictKeyId, DictKeyId);
	// Dictionary key code
	MYSQL_SYNTHESIZE(std::string, keyCode, KeyCode);
	// Dictionary key name
	MYSQL_SYNTHESIZE(std::string, keyName, KeyName);
	// Remark
	MYSQL_SYNTHESIZE(std::string, remark, Remark);
	// Deleted status flag (0: active, 1: deleted)
	MYSQL_SYNTHESIZE(std::int32_t, deletedFlag, DeletedFlag);
	// Last update time
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	// Creation time
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
	DictKeyDO() : BaseDO("t_dict_key")
	{
		MYSQL_ADD_FIELD_PK("dict_key_id", "ull", dictKeyId);
		MYSQL_ADD_FIELD_NULLABLE("key_code", "s", keyCode, false);
		MYSQL_ADD_FIELD_NULLABLE("key_name", "s", keyName, false);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
	}
};

// Smart pointer alias for DictKeyDO
typedef std::shared_ptr<DictKeyDO> PtrDictKeyDO;

#endif // !_DICT_KEY_DO_
