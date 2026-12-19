#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:38:00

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
#ifndef _WAYBILL_DETAIL_MAPPER_H_
#define _WAYBILL_DETAIL_MAPPER_H_

#include "Mapper.h"
#include "domain/do/waybill/WaybillDetailDO.h"

class WaybillDetailMapper : public Mapper<PtrWaybillDetailDO>
{
public:
	PtrWaybillDetailDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<WaybillDetailDO>();
		data->setWaybillId(resultSet->getUInt64("waybill_id"));
		data->setWaybillNumber(std::string(resultSet->getString("waybill_number")));
		data->setWaybillStatus(resultSet->getInt("waybill_status"));
		// Every string field is filled so that the getter never touches a null
		data->setRouteName(resultSet->isNull("route_name")
			? std::string()
			: std::string(resultSet->getString("route_name")));
		data->setLeadSealNumber(resultSet->isNull("lead_seal_number")
			? std::string()
			: std::string(resultSet->getString("lead_seal_number")));
		data->setDriverName(resultSet->isNull("driver_name")
			? std::string()
			: std::string(resultSet->getString("driver_name")));
		data->setVehicleNumber(resultSet->isNull("vehicle_number")
			? std::string()
			: std::string(resultSet->getString("vehicle_number")));
		return data;
	}
};

#endif // !_WAYBILL_DETAIL_MAPPER_H_
