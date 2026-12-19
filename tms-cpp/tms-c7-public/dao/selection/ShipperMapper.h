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
#ifndef _SHIPPER_MAPPER_
#define _SHIPPER_MAPPER_

#include "Mapper.h"
#include "domain/do/selection/ShipperDO.h"

/**
 * ResultSet mapper for shipper name selection columns of table t_shipper.
 */
class ShipperNameMapper : public Mapper<PtrShipperDO>
{
public:
	PtrShipperDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<ShipperDO>();
		data->setShipperId(static_cast<std::uint64_t>(resultSet->getUInt64("shipper_id")));
		data->setConsignor(resultSet->isNull("consignor") ? std::string() : resultSet->getString("consignor").asStdString());
		return data;
	}
};

#endif // !_SHIPPER_MAPPER_
