#pragma once
#ifndef _LOAD_UNLOAD_RECORD_LIST_MAPPER_
#define _LOAD_UNLOAD_RECORD_LIST_MAPPER_

#include "Mapper.h"
#include "domain/do/selection/WaybillVoucherDO.h"

class LoadUnloadRecordListMapper : public Mapper<PtrWaybillVoucherDO>
{
public:
	PtrWaybillVoucherDO mapper(ResultSet* resultSet) const override
	{
		PtrWaybillVoucherDO data = std::make_shared<WaybillVoucherDO>();
		data->setWaybillVoucherId(resultSet->getUInt64("waybill_voucher_id"));
		if (!resultSet->isNull("type"))
			data->setType(resultSet->getInt("type"));
		if (!resultSet->isNull("location"))
			data->setLocation(resultSet->getString("location"));
		if (!resultSet->isNull("create_time"))
			data->setCreateTime(resultSet->getString("create_time"));
		return data;
	}
};

#endif 