#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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
#include "Mapper.h"
#include "domain/do/hermir/WaybillVoucherDO.h"

class WaybillVoucherMapper : public Mapper<PtrWaybillVoucherDO>
{
public:
	PtrWaybillVoucherDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<WaybillVoucherDO>();
		data->setWaybillVoucherId(resultSet->getInt64("waybill_voucher_id"));
		if (!resultSet->isNull("waybill_id")) data->setWaybillId(resultSet->getInt64("waybill_id"));
		if (!resultSet->isNull("type")) data->setType(resultSet->getInt("type"));
		if (!resultSet->isNull("attachment")) data->setAttachment(resultSet->getString("attachment"));
		if (!resultSet->isNull("scene_attachment")) data->setSceneAttachment(resultSet->getString("scene_attachment"));
		if (!resultSet->isNull("pound_list_attachment")) data->setPoundListAttachment(resultSet->getString("pound_list_attachment"));
		if (!resultSet->isNull("location")) data->setLocation(resultSet->getString("location"));
		if (!resultSet->isNull("longitude")) data->setLongitude(resultSet->getString("longitude"));
		if (!resultSet->isNull("latitude")) data->setLatitude(resultSet->getString("latitude"));
		if (!resultSet->isNull("create_time")) data->setCreateTime(resultSet->getString("create_time"));
		return data;
	}
};
