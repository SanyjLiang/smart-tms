#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2025/07/16 15:47:39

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
#ifndef _DRIVERLISTMAPPER_H_
#define _DRIVERLISTMAPPER_H_
#include "Mapper.h"
#include "domain/do/DriverListDO.h"

class DriverListMapper : public Mapper<PtrDriverListDO>
{
public:
	PtrDriverListDO mapper(ResultSet* resultSet) const override
	{
		PtrDriverListDO data = std::make_shared<DriverListDO>();
		data->setDriverId(resultSet->getUInt64("driver_id"));
		data->setDriverName(resultSet->getString("driver_name"));
		data->setTelephone(resultSet->getString("telephone"));
		data->setVehicleClass(resultSet->getString("vehicle_class"));
		return data;
	}
};

#endif // !_DRIVERLISTMAPPER_H_