#pragma once
#ifndef _WAYBILL_DTO_
#define _WAYBILL_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// One load / unload record shown in the record list
class GoodsHandleRecordDTO : public oatpp::DTO
{
	DTO_INIT(GoodsHandleRecordDTO, DTO);
	// Load / unload voucher id
	API_DTO_FIELD_DEFAULT(UInt64, voucherId, ZH_WORDS_GETTER("waybill.field.voucherId"));
	// Load / unload type, 1 load and 2 unload
	API_DTO_FIELD_DEFAULT(Int32, type, ZH_WORDS_GETTER("waybill.field.type"));
	// Load / unload location
	API_DTO_FIELD_DEFAULT(String, location, ZH_WORDS_GETTER("waybill.field.location"));
	// Load / unload operate time
	API_DTO_FIELD_DEFAULT(String, operateTime, ZH_WORDS_GETTER("waybill.field.operateTime"));
};

// Payload of the load / unload record list, the rows are always present
class GoodsHandleRecordListDTO : public oatpp::DTO
{
	DTO_INIT(GoodsHandleRecordListDTO, DTO);
	// Load / unload record rows
	DTO_FIELD(List<GoodsHandleRecordDTO::Wrapper>, rows) =
		List<GoodsHandleRecordDTO::Wrapper>::createShared();
	DTO_FIELD_INFO(rows)
	{
		info->description = ZH_WORDS_GETTER("waybill.field.recordList");
	}
};

// Payload of one load / unload record detail
class GoodsHandleRecordDetailDTO : public oatpp::DTO
{
	DTO_INIT(GoodsHandleRecordDetailDTO, DTO);
	// Load / unload voucher id
	API_DTO_FIELD_DEFAULT(UInt64, voucherId, ZH_WORDS_GETTER("waybill.field.voucherId"));
	// Waybill id the voucher belongs to
	API_DTO_FIELD_DEFAULT(UInt64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"));
	// Load / unload type, 1 load and 2 unload
	API_DTO_FIELD_DEFAULT(Int32, type, ZH_WORDS_GETTER("waybill.field.type"));
	// Load / unload location
	API_DTO_FIELD_DEFAULT(String, location, ZH_WORDS_GETTER("waybill.field.location"));
	// Longitude of the location
	API_DTO_FIELD_DEFAULT(String, longitude, ZH_WORDS_GETTER("waybill.field.longitude"));
	// Latitude of the location
	API_DTO_FIELD_DEFAULT(String, latitude, ZH_WORDS_GETTER("waybill.field.latitude"));
	// Voucher attachment reference
	API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("waybill.field.attachment"));
	// Photo of the driver and the vehicle
	API_DTO_FIELD_DEFAULT(String, sceneAttachment, ZH_WORDS_GETTER("waybill.field.sceneAttachment"));
	// Pound list attachment reference
	API_DTO_FIELD_DEFAULT(String, poundListAttachment, ZH_WORDS_GETTER("waybill.field.poundListAttachment"));
	// Pound weight of this load / unload
	API_DTO_FIELD_DEFAULT(Float64, poundWeight, ZH_WORDS_GETTER("waybill.field.poundWeight"));
	// Load / unload operate time
	API_DTO_FIELD_DEFAULT(String, operateTime, ZH_WORDS_GETTER("waybill.field.operateTime"));
};

// Payload of the waybill detail
class WaybillDTO : public oatpp::DTO
{
	DTO_INIT(WaybillDTO, DTO);
	// Waybill id
	API_DTO_FIELD_DEFAULT(UInt64, waybillId, ZH_WORDS_GETTER("waybill.detail.waybillId"));
	// Waybill number
	API_DTO_FIELD_DEFAULT(String, waybillNumber, ZH_WORDS_GETTER("waybill.detail.waybillNumber"));
	// Waybill status, 10 waiting, 20 transporting, 30 completed, 50 cancelled
	API_DTO_FIELD_DEFAULT(Int32, waybillStatus, ZH_WORDS_GETTER("waybill.detail.waybillStatus"));
	// Route name
	API_DTO_FIELD_DEFAULT(String, routeName, ZH_WORDS_GETTER("waybill.detail.routeName"));
	// Lead seal number
	API_DTO_FIELD_DEFAULT(String, leadSealNumber, ZH_WORDS_GETTER("waybill.detail.leadSealNumber"));
	// Driver name
	API_DTO_FIELD_DEFAULT(String, driverName, ZH_WORDS_GETTER("waybill.detail.driverName"));
	// Vehicle number
	API_DTO_FIELD_DEFAULT(String, vehicleNumber, ZH_WORDS_GETTER("waybill.detail.vehicleNumber"));
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILL_DTO_
