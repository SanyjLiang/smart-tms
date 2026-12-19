#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/26 17:00:00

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
#ifndef _DICT_VALUE_MAPPER_H_
#define _DICT_VALUE_MAPPER_H_

#include "Mapper.h"
#include "domain/do/data_selection/DictValueDO.h"

/**
 * Map one dictionary value row into DictValueDO.
 * The numeric IDs are stored as strings, matching the DO definition.
 */
class DictValueMapper : public Mapper<PtrDictValueDO>
{
public:
	PtrDictValueDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<DictValueDO>();
		data->setDictValueId(resultSet->getUInt64("dict_value_id"));
		data->setDictKeyId(resultSet->getUInt64("dict_key_id"));
		data->setValueCode(std::string(resultSet->getString("value_code")));
		data->setValueName(std::string(resultSet->getString("value_name")));
		data->setSort(resultSet->getInt("sort"));
		// Columns that are not selected by the dictionary query keep safe defaults
		// so that a getter never dereferences a null pointer.
		data->setRemark(std::string());
		data->setDeletedFlag(0);
		data->setUpdateTime(std::string());
		data->setCreateTime(std::string());
		return data;
	}
};

#endif // !_DICT_VALUE_MAPPER_H_
