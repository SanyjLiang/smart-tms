#pragma once
#include "Mapper.h"

#include "domain/do/waybill/WaybillDO.h"
#include "domain/do/waybill/WaybillVoucherDO.h"

#include <string>

// Read a nullable string column, a NULL value becomes an empty string
inline std::string readNullableString(ResultSet* resultSet, const char* column)
{
	return resultSet->isNull(column) ? std::string() : std::string(resultSet->getString(column));
}

// Waybill row that supplies the pound weight of a load / unload record
class PtrWaybillNodeMapper : public Mapper<PtrWaybillDO>
{
public:
	PtrWaybillDO mapper(ResultSet* resultSet) const override
	{
		PtrWaybillDO data = std::make_shared<WaybillDO>();
		data->setWaybillId(std::stoll(resultSet->getString("waybill_id")));
		data->setLoadPoundListQuantity(readNullableString(resultSet, "load_pound_list_quantity"));
		data->setUnloadPoundListQuantity(readNullableString(resultSet, "unload_pound_list_quantity"));
		return data;
	}
};

// Load / unload voucher row, every column used by the response is selected
class PtrWaybillVoucherDetailMapper : public Mapper<PtrWaybillVoucherDO>
{
public:
	PtrWaybillVoucherDO mapper(ResultSet* resultSet) const override
	{
		PtrWaybillVoucherDO data = std::make_shared<WaybillVoucherDO>();
		data->setWaybillVoucherId(std::stoll(resultSet->getString("waybill_voucher_id")));
		data->setWaybillId(std::stoll(resultSet->getString("waybill_id")));
		data->setType(resultSet->getInt("type"));
		data->setAttachment(readNullableString(resultSet, "attachment"));
		data->setSceneAttachment(readNullableString(resultSet, "scene_attachment"));
		data->setPoundListAttachment(readNullableString(resultSet, "pound_list_attachment"));
		data->setLocation(readNullableString(resultSet, "location"));
		data->setLongitude(readNullableString(resultSet, "longitude"));
		data->setLatitude(readNullableString(resultSet, "latitude"));
		data->setCreateTime(readNullableString(resultSet, "create_time"));
		return data;
	}
};
