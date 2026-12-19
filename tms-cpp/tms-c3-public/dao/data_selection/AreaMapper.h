#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: VerdandiSkuld(Kugelblize)
 @Date: 2026/11/30 23:50:00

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
#ifndef _AREA_MAPPER_
#define _AREA_MAPPER_

#include "Mapper.h"
#include "domain/do/AreaDO.h"

/**
 * Result set mapper of the area children query.
 */
class AreaMapper : public Mapper<AreaDO>
{
public:
    AreaDO mapper(ResultSet* resultSet) const override
    {
        AreaDO data;
        data.setAreaCode(resultSet->getUInt("area_code"));
        data.setAreaName(resultSet->getString("area_name").asStdString());
        data.setSubCount(resultSet->getInt("sub_count"));
        return data;
    }
};

#endif // !_AREA_MAPPER_
