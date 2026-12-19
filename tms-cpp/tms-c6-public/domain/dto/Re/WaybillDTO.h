#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/21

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
#ifndef _WAYBILL_DTO_
#define _WAYBILL_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class WaybillRecordAddDTO : public oatpp::DTO
{
	DTO_INIT(WaybillRecordAddDTO, DTO);
	// Waybill ID
	API_DTO_FIELD_DEFAULT(Int64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"));
	// Voucher type: 1 loading record, 2 unloading record (aligned with C8 add-load-unload)
	API_DTO_FIELD_DEFAULT(Int32, type, ZH_WORDS_GETTER("waybill.field.type"));
	// Receipt image URL
	API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("waybill.field.attachment"));
	// Person and vehicle group photo URL
	API_DTO_FIELD_DEFAULT(String, sceneAttachment, ZH_WORDS_GETTER("waybill.field.sceneAttachment"));
	// Pound list image URL
	API_DTO_FIELD_DEFAULT(String, poundListAttachment, ZH_WORDS_GETTER("waybill.field.poundListAttachment"));
	// Upload location
	API_DTO_FIELD_DEFAULT(String, location, ZH_WORDS_GETTER("waybill.field.location"));
	// Latitude
	API_DTO_FIELD_DEFAULT(Float64, latitude, ZH_WORDS_GETTER("waybill.field.latitude"));
	// Longitude
	API_DTO_FIELD_DEFAULT(Float64, longitude, ZH_WORDS_GETTER("waybill.field.longitude"));
	// Pound list weight (named poundWeight to match C8)
	API_DTO_FIELD_DEFAULT(Float64, poundWeight, ZH_WORDS_GETTER("waybill.field.poundListQuantity"));
	// Operate time (named operateTime to match C8)
	API_DTO_FIELD_DEFAULT(String, operateTime, ZH_WORDS_GETTER("waybill.field.uploadTime"));
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILL_DTO_
