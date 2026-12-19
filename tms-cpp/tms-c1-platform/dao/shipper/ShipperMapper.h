#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: white1
 @Date: 2026/11/27 22:00:00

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
#ifndef _SHIPPERMAPPER_H_
#define _SHIPPERMAPPER_H_

#include "Mapper.h"
#include "domain/do/shipper/ShipperDO.h"

class ShipperMapper : public Mapper<PtrShipperDO> {
public:
    PtrShipperDO mapper(ResultSet* resultSet) const override {
        auto data = std::make_shared<ShipperDO>();
        // Read every value by column name so the mapping never shifts
        data->setShipperId(resultSet->getInt64("shipper_id"));
        data->setShortName(resultSet->getString("short_name"));
        data->setConsignor(resultSet->getString("consignor"));
        return data;
    }
};

#endif // !_SHIPPERMAPPER_H_
