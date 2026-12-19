#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/29 22:05:00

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
#ifndef _DICT_MAPPER_
#define _DICT_MAPPER_

#include "Mapper.h"
#include "domain/do/selection/DictKeyDO.h"
#include "domain/do/selection/DictValueDO.h"

/**
 * ResultSet mapper for selected columns of table t_dict_key.
 */
class DictKeyMapper : public Mapper<PtrDictKeyDO>
{
public:
	PtrDictKeyDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<DictKeyDO>();
		data->setDictKeyId(static_cast<std::uint64_t>(resultSet->getUInt64("dict_key_id")));
		data->setKeyCode(resultSet->isNull("key_code") ? std::string() : resultSet->getString("key_code").asStdString());
		data->setKeyName(resultSet->isNull("key_name") ? std::string() : resultSet->getString("key_name").asStdString());
		return data;
	}
};

/**
 * ResultSet mapper for selected columns of table t_dict_value.
 */
class DictValueMapper : public Mapper<PtrDictValueDO>
{
public:
	PtrDictValueDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<DictValueDO>();
		data->setDictValueId(static_cast<std::uint64_t>(resultSet->getUInt64("dict_value_id")));
		data->setDictKeyId(static_cast<std::uint64_t>(resultSet->getUInt64("dict_key_id")));
		data->setValueCode(resultSet->isNull("value_code") ? std::string() : resultSet->getString("value_code").asStdString());
		data->setValueName(resultSet->isNull("value_name") ? std::string() : resultSet->getString("value_name").asStdString());
		data->setSort(static_cast<std::int32_t>(resultSet->getInt("sort")));
		return data;
	}
};

#endif // !_DICT_MAPPER_
