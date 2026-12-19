#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/12/01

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
#ifndef _SHIPPER_MAPPER_H_
#define _SHIPPER_MAPPER_H_

#include "Mapper.h"
#include "domain/do/owner/ShipperDO.h"

/**
 * Result set mapper of the shipper table.
 * Only the columns that are really selected by the DAO are mapped.
 */
class ShipperMapper : public Mapper<PtrShipperDO>
{
public:
    PtrShipperDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<ShipperDO>();
        data->setShipperId(resultSet->getUInt64("shipper_id"));
        data->setConsignor(resultSet->getString("consignor").asStdString());
        return data;
    }
};

#endif // !_SHIPPER_MAPPER_H_
