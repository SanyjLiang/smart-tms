/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/23 23:40:29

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

#include "stdafx.h"
#include "Mapper.h"
#include "domain/do/data_selection/ShipperDO.h"

class ShipperMapper : public Mapper<PtrShipperDO>
{
public:
    PtrShipperDO mapper(ResultSet* resultSet) const override
    {
        PtrShipperDO shipperDO = std::make_shared<ShipperDO>();
        shipperDO->setShipperId(resultSet->getUInt64("shipper_id"));
        shipperDO->setConsignor(resultSet->getString("consignor"));
        shipperDO->setEnterpriseId(resultSet->getUInt64("enterprise_id"));
        return shipperDO;
    }
};

#endif
