#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: VerdandiSkuld(Kugelblize)
 @Date: 2026/11/28 04:30:00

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
#ifndef _DICT_OPTION_MAPPER_
#define _DICT_OPTION_MAPPER_

#include "Mapper.h"
#include "domain/do/DictValueDO.h"

/**
 * Result set mapper of the dictionary option query.
 */
class DictOptionMapper : public Mapper<DictValueDO>
{
public:
    DictValueDO mapper(ResultSet* resultSet) const override
    {
        DictValueDO data;
        data.setDictValueId(resultSet->getUInt64("dict_value_id"));
        data.setDictKeyId(resultSet->getUInt64("dict_key_id"));
        data.setValueCode(resultSet->getString("value_code"));
        data.setValueName(resultSet->getString("value_name"));
        data.setSort(resultSet->getInt("sort"));
        return data;
    }
};

#endif // !_DICT_OPTION_MAPPER_
