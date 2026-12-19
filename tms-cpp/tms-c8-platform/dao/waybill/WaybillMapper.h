#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/24 16:40:11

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
#ifndef _WAYBILL_MAPPER_
#define _WAYBILL_MAPPER_
#include "Mapper.h"
#include "domain/do/waybill/WaybillDO.h"

class WaybillMapper : public Mapper<PtrWaybillDO>
{
public:
	PtrWaybillDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<WaybillDO>();
		data->setWaybillId(resultSet->getUInt64("waybill_id"));
		data->setWaybillNumber(resultSet->getString("waybill_number"));
		data->setEnterpriseId(resultSet->getUInt64("enterprise_id"));
		data->setShipperId(resultSet->getUInt64("shipper_id"));
		data->setDriverId(resultSet->getUInt64("driver_id"));
		data->setVehicleId(resultSet->getUInt64("vehicle_id"));
		data->setWaybillStatus(resultSet->getInt("waybill_status"));
		if (!resultSet->isNull("complete_time"))
			data->setCompleteTime(resultSet->getString("complete_time"));
		data->setSettleType(resultSet->getInt("settle_type"));
		data->setCashPayStatus(resultSet->getInt("cash_pay_status"));
		data->setPayableCashAmount(resultSet->getDouble("payable_cash_amount"));
		data->setPayableOilCardAmount(resultSet->getDouble("payable_oil_card_amount"));
		return data;
	}
};
#endif // !_WAYBILL_MAPPER_
