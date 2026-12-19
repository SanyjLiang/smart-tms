#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:40:00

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
#ifndef _WAYBILL_VOUCHER_MAPPER_H_
#define _WAYBILL_VOUCHER_MAPPER_H_

#include "Mapper.h"
#include "domain/do/waybill/WaybillVoucherDO.h"

class WaybillVoucherMapper : public Mapper<PtrWaybillVoucherDO>
{
public:
	PtrWaybillVoucherDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<WaybillVoucherDO>();
		data->setWaybillVoucherId(
			resultSet->getUInt64("waybill_voucher_id"));
		// Every field is filled so that the getter never touches a null
		data->setWaybillId(resultSet->isNull("waybill_id")
			? 0
			: resultSet->getUInt64("waybill_id"));
		data->setType(resultSet->isNull("type") ? 0 : resultSet->getInt("type"));
		data->setAttachment(resultSet->isNull("attachment")
			? std::string()
			: std::string(resultSet->getString("attachment")));
		data->setSceneAttachment(resultSet->isNull("scene_attachment")
			? std::string()
			: std::string(resultSet->getString("scene_attachment")));
		data->setPoundListAttachment(resultSet->isNull("pound_list_attachment")
			? std::string()
			: std::string(resultSet->getString("pound_list_attachment")));
		data->setLocation(resultSet->isNull("location")
			? std::string()
			: std::string(resultSet->getString("location")));
		data->setLongitude(resultSet->isNull("longitude")
			? std::string()
			: std::string(resultSet->getString("longitude")));
		data->setLatitude(resultSet->isNull("latitude")
			? std::string()
			: std::string(resultSet->getString("latitude")));
		data->setCreateTime(resultSet->isNull("create_time")
			? std::string()
			: std::string(resultSet->getString("create_time")));
		if (!resultSet->isNull("pound_weight"))
			data->poundWeight = resultSet->getDouble("pound_weight");
		return data;
	}
};

#endif // !_WAYBILL_VOUCHER_MAPPER_H_
