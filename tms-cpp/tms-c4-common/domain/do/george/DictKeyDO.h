#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: George_wang
 @Date: 2026/11/27 00:50:00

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

#ifndef _DICTKEYDO_H_
#define _DICTKEYDO_H_
#include "../DoInclude.h"

/**
 * Dictionary key table (t_dict_key)
 */
class DictKeyDO : public BaseDO
{
	// dict key id
	MYSQL_SYNTHESIZE(std::int64_t, dictKeyId, DictKeyId);
	// key code
	MYSQL_SYNTHESIZE(std::string, keyCode, KeyCode);
	// key name
	MYSQL_SYNTHESIZE(std::string, keyName, KeyName);
	// remark
	MYSQL_SYNTHESIZE(std::string, remark, Remark);
	// deleted flag
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// update time
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	// create time
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
	DictKeyDO() : BaseDO("t_dict_key")
	{
		MYSQL_ADD_FIELD_PK("dict_key_id", "ll", dictKeyId);
		MYSQL_ADD_FIELD("key_code", "s", keyCode);
		MYSQL_ADD_FIELD("key_name", "s", keyName);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<DictKeyDO> PtrDictKeyDO;

#endif // !_DICTKEYDO_H_
