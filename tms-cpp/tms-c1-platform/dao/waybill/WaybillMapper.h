#pragma once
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
		data->setWaybillId(resultSet->getInt64("waybill_id"));
		data->setWaybillNumber(resultSet->getString("waybill_number"));
		data->setShipperId(resultSet->getInt64("shipper_id"));
		data->setEnterpriseId(resultSet->getInt64("enterprise_id"));
		data->setVehicleId(resultSet->getInt64("vehicle_id"));
		data->setWaybillStatus(resultSet->getInt("waybill_status"));
		// WaybillDO 里这两个是 std::string（decimal 按字符串存）
		data->setReceiveAmount(resultSet->getString("receive_amount"));
		data->setPayableAmount(resultSet->getString("payable_amount"));
		return data;
	}
};

#endif // !_WAYBILL_MAPPER_
