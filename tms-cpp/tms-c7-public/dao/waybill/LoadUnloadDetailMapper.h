#pragma once
#ifndef _LOAD_UNLOAD_DETAIL_MAPPER_
#define _LOAD_UNLOAD_DETAIL_MAPPER_

#include "Mapper.h"
#include "domain/do/selection/WaybillVoucherDO.h"
class LoadUnloadDetailMapper : public Mapper<PtrWaybillVoucherDO>
{
public:
	PtrWaybillVoucherDO mapper(ResultSet* resultSet) const override
	{
		PtrWaybillVoucherDO data = std::make_shared<WaybillVoucherDO>();
		data->setWaybillVoucherId(resultSet->getUInt64("waybill_voucher_id"));
		if (!resultSet->isNull("waybill_id"))
			data->setWaybillId(resultSet->getUInt64("waybill_id"));
		if (!resultSet->isNull("type"))
			data->setType(resultSet->getInt("type"));
		if (!resultSet->isNull("location"))
			data->setLocation(resultSet->getString("location"));
		if (!resultSet->isNull("longitude"))
			data->setLongitude(static_cast<double>(resultSet->getDouble("longitude")));
		if (!resultSet->isNull("latitude"))
			data->setLatitude(static_cast<double>(resultSet->getDouble("latitude")));
		if (!resultSet->isNull("attachment"))
			data->setAttachment(resultSet->getString("attachment"));
		if (!resultSet->isNull("scene_attachment"))
			data->setSceneAttachment(resultSet->getString("scene_attachment"));
		if (!resultSet->isNull("pound_list_attachment"))
			data->setPoundListAttachment(resultSet->getString("pound_list_attachment"));
		if (!resultSet->isNull("create_time"))
			data->setCreateTime(resultSet->getString("create_time"));
		return data;
	}
};

#endif 
