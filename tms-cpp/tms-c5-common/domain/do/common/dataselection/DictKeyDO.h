#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yi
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
#ifndef _DICT_KEY_DO_H_
#define _DICT_KEY_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * DictKey data object, mapped to table t_dict_key.
 */
class DictKeyDO : public BaseDO
{
	// Primary key, Dict key id
	MYSQL_SYNTHESIZE(int64_t, dictKeyId, DictKeyId);
	// Key code
	MYSQL_SYNTHESIZE(string, keyCode, KeyCode);
	// Key name
	MYSQL_SYNTHESIZE(string, keyName, KeyName);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Deleted flag
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	DictKeyDO() : BaseDO("t_dict_key")
	{
		MYSQL_ADD_FIELD_PK("dict_key_id", "ll", dictKeyId);
		MYSQL_ADD_FIELD("key_code", "s", keyCode);
		MYSQL_ADD_FIELD("key_name", "s", keyName);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<DictKeyDO> PtrDictKeyDO;

#endif // !_DICT_KEY_DO_H_
