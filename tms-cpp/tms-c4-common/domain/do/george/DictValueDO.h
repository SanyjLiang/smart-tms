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

#ifndef _DICTVALUEDO_H_
#define _DICTVALUEDO_H_
#include "../DoInclude.h"

/**
 * Dictionary value table (t_dict_value)
 */
class DictValueDO : public BaseDO
{
	// dict value id
	MYSQL_SYNTHESIZE(std::int64_t, dictValueId, DictValueId);
	// dict key id
	MYSQL_SYNTHESIZE(std::int64_t, dictKeyId, DictKeyId);
	// value code
	MYSQL_SYNTHESIZE(std::string, valueCode, ValueCode);
	// value name
	MYSQL_SYNTHESIZE(std::string, valueName, ValueName);
	// remark
	MYSQL_SYNTHESIZE(std::string, remark, Remark);
	// sort
	MYSQL_SYNTHESIZE(int, sort, Sort);
	// deleted flag
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// update time
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	// create time
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
	DictValueDO() : BaseDO("t_dict_value")
	{
		MYSQL_ADD_FIELD_PK("dict_value_id", "ll", dictValueId);
		MYSQL_ADD_FIELD("dict_key_id", "ll", dictKeyId);
		MYSQL_ADD_FIELD("value_code", "s", valueCode);
		MYSQL_ADD_FIELD("value_name", "s", valueName);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD("sort", "i", sort);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<DictValueDO> PtrDictValueDO;

#endif // !_DICTVALUEDO_H_
