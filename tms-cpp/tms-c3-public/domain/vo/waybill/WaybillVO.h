#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/19 21:05:00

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
#ifndef _WAYBILL_VO_
#define _WAYBILL_VO_

#include "../../GlobalInclude.h"
#include "../../dto/waybill/WaybillDTO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Waybill detail response data, the "data" object of the get-detail interface.
 */
class WaybillDetailDTO : public oatpp::DTO
{
	DTO_INIT(WaybillDetailDTO, DTO);

	// Waybill id
	DTO_FIELD(UInt64, waybillId);
	DTO_FIELD_INFO(waybillId) { info->description = ZH_WORDS_GETTER("waybill.field.waybill_id"); }

	// Waybill number
	DTO_FIELD(String, waybillNumber);
	DTO_FIELD_INFO(waybillNumber) { info->description = ZH_WORDS_GETTER("waybill.field.waybill_number"); }

	// Waybill status: 10 waiting, 20 transporting, 30 finished, 50 canceled
	DTO_FIELD(Int32, waybillStatus);
	DTO_FIELD_INFO(waybillStatus) { info->description = ZH_WORDS_GETTER("waybill.field.waybill_status"); }

	// Transport route name
	DTO_FIELD(String, routeName);
	DTO_FIELD_INFO(routeName) { info->description = ZH_WORDS_GETTER("waybill.field.route_name"); }

	// Lead seal number
	DTO_FIELD(String, leadSealNumber);
	DTO_FIELD_INFO(leadSealNumber) { info->description = ZH_WORDS_GETTER("waybill.field.lead_seal_number"); }

	// Driver name
	DTO_FIELD(String, driverName);
	DTO_FIELD_INFO(driverName) { info->description = ZH_WORDS_GETTER("waybill.field.driver_name"); }

	// Vehicle number
	DTO_FIELD(String, vehicleNumber);
	DTO_FIELD_INFO(vehicleNumber) { info->description = ZH_WORDS_GETTER("waybill.field.vehicle_number"); }
};

/**
 * Json view object of the "get waybill detail" response.
 */
class WaybillDetailJsonVO : public JsonVO<WaybillDetailDTO::Wrapper>
{
	DTO_INIT(WaybillDetailJsonVO, JsonVO<WaybillDetailDTO::Wrapper>);
};

/**
 * One loading/unloading record of the record list interface.
 */
class LoadUnloadRecordListItemDTO : public oatpp::DTO
{
	DTO_INIT(LoadUnloadRecordListItemDTO, DTO);

	// Voucher id
	DTO_FIELD(UInt64, voucherId);
	DTO_FIELD_INFO(voucherId) { info->description = ZH_WORDS_GETTER("waybill.field.voucher_id"); }

	// Voucher type: 1 loading, 2 unloading
	DTO_FIELD(Int32, type);
	DTO_FIELD_INFO(type) { info->description = ZH_WORDS_GETTER("waybill.field.voucher_type"); }

	// Loading/unloading place
	DTO_FIELD(String, location);
	DTO_FIELD_INFO(location) { info->description = ZH_WORDS_GETTER("waybill.field.location"); }

	// Loading/unloading operation time
	DTO_FIELD(String, operateTime);
	DTO_FIELD_INFO(operateTime) { info->description = ZH_WORDS_GETTER("waybill.field.operate_time"); }
};

/**
 * Loading/unloading record list response data.
 */
class LoadUnloadRecordListDTO : public oatpp::DTO
{
	DTO_INIT(LoadUnloadRecordListDTO, DTO);

	// Loading/unloading record list
	DTO_FIELD(List<LoadUnloadRecordListItemDTO::Wrapper>, rows) =
		List<LoadUnloadRecordListItemDTO::Wrapper>::createShared();
	DTO_FIELD_INFO(rows) { info->description = ZH_WORDS_GETTER("waybill.field.voucher_list"); }
};

/**
 * Json view object of the "get loading/unloading record list" response.
 */
class LoadUnloadRecordListJsonVO : public JsonVO<LoadUnloadRecordListDTO::Wrapper>
{
	DTO_INIT(LoadUnloadRecordListJsonVO, JsonVO<LoadUnloadRecordListDTO::Wrapper>);
};

/**
 * Loading/unloading record detail, the "data" part of the record detail,
 * add-record and modify-record responses.
 */
class LoadUnloadDetailDTO : public oatpp::DTO
{
	DTO_INIT(LoadUnloadDetailDTO, DTO);

	// Voucher id
	DTO_FIELD(UInt64, voucherId, "voucherId");
	DTO_FIELD_INFO(voucherId) { info->description = "voucher id"; }

	// Waybill id
	DTO_FIELD(UInt64, waybillId, "waybillId");
	DTO_FIELD_INFO(waybillId) { info->description = "waybill id"; }

	// Voucher type
	DTO_FIELD(Int32, type, "type");
	DTO_FIELD_INFO(type) { info->description = "voucher type"; }

	// Loading/unloading place
	DTO_FIELD(String, location, "location");
	DTO_FIELD_INFO(location) { info->description = "location"; }

	// Longitude
	DTO_FIELD(String, longitude, "longitude");
	DTO_FIELD_INFO(longitude) { info->description = "longitude"; }

	// Latitude
	DTO_FIELD(String, latitude, "latitude");
	DTO_FIELD_INFO(latitude) { info->description = "latitude"; }

	// Voucher attachment file keys
	DTO_FIELD(String, attachment, "attachment");
	DTO_FIELD_INFO(attachment) { info->description = "voucher attachment"; }

	// Driver and vehicle photo file keys
	DTO_FIELD(String, sceneAttachment, "sceneAttachment");
	DTO_FIELD_INFO(sceneAttachment) { info->description = "driver and vehicle photo"; }

	// Pound list attachment file keys
	DTO_FIELD(String, poundListAttachment, "poundListAttachment");
	DTO_FIELD_INFO(poundListAttachment) { info->description = "pound list attachment"; }

	// Pound weight
	DTO_FIELD(Float64, poundWeight, "poundWeight");
	DTO_FIELD_INFO(poundWeight) { info->description = "pound weight"; }

	// Loading/unloading operation time
	DTO_FIELD(String, operateTime, "operateTime");
	DTO_FIELD_INFO(operateTime) { info->description = "operation time"; }
};

/**
 * Json view object of the "get one loading/unloading record" response.
 */
class LoadUnloadDetailJsonVO : public JsonVO<LoadUnloadDetailDTO::Wrapper>
{
	DTO_INIT(LoadUnloadDetailJsonVO, JsonVO<LoadUnloadDetailDTO::Wrapper>);
};

/**
 * Json view object of the add-record and modify-record responses.
 */
class LoadUnloadEditJsonVO : public JsonVO<LoadUnloadDetailDTO::Wrapper>
{
	DTO_INIT(LoadUnloadEditJsonVO, JsonVO<LoadUnloadDetailDTO::Wrapper>);
};

/**
 * Modify lead seal number response data.
 */
class ModifyLeadSealVO : public oatpp::DTO
{
	DTO_INIT(ModifyLeadSealVO, DTO);

	// Waybill id
	DTO_FIELD(UInt64, waybillId, "waybillId");
	DTO_FIELD_INFO(waybillId) { info->description = "waybill id"; }

	// New lead seal number
	DTO_FIELD(String, leadSealNumber, "leadSealNumber");
	DTO_FIELD_INFO(leadSealNumber) { info->description = "lead seal number"; }

	// Update time
	DTO_FIELD(String, updateTime, "updateTime");
	DTO_FIELD_INFO(updateTime) { info->description = "update time"; }
};

/**
 * Json view object of the modify-lead-seal response.
 */
class ModifyLeadSealJsonVO : public JsonVO<ModifyLeadSealVO::Wrapper>
{
	DTO_INIT(ModifyLeadSealJsonVO, JsonVO<ModifyLeadSealVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_VO_
