#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 22:20:00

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
#ifndef _ADD_LOAD_UNLOAD_DTO_
#define _ADD_LOAD_UNLOAD_DTO_

#include "../../GlobalInclude.h"
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of the endpoint "add load / unload record".
 * The fields are exactly the fields of the load / unload form of the client:
 * voucher, scene photo, pound list, location, coordinates, pound weight and
 * the upload time.
 */
class AddLoadUnloadDTO : public oatpp::DTO
{
	DTO_INIT(AddLoadUnloadDTO, DTO);

	// Waybill ID
	DTO_FIELD(UInt64, waybillId) = 10001;
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybillId");
		info->required = true;
	}

	// Voucher type, 1 load, 2 unload
	DTO_FIELD(Int32, type) = 1;
	DTO_FIELD_INFO(type) {
		info->description = ZH_WORDS_GETTER("waybill.field.loadUnloadType");
		info->required = true;
	}

	// Voucher attachment, several images separated by comma
	DTO_FIELD(String, attachment) = "";
	DTO_FIELD_INFO(attachment) {
		info->description = ZH_WORDS_GETTER("waybill.field.attachment");
		info->required = true;
	}

	// Scene attachment, photo of the driver and the vehicle
	DTO_FIELD(String, sceneAttachment) = "";
	DTO_FIELD_INFO(sceneAttachment) {
		info->description = ZH_WORDS_GETTER("waybill.field.sceneAttachment");
	}

	// Pound list attachment
	DTO_FIELD(String, poundListAttachment) = "";
	DTO_FIELD_INFO(poundListAttachment) {
		info->description = ZH_WORDS_GETTER("waybill.field.poundListAttachment");
	}

	// Location text
	DTO_FIELD(String, location) = "";
	DTO_FIELD_INFO(location) {
		info->description = ZH_WORDS_GETTER("waybill.field.location");
	}

	// Longitude
	DTO_FIELD(String, longitude) = "";
	DTO_FIELD_INFO(longitude) {
		info->description = ZH_WORDS_GETTER("waybill.field.longitude");
	}

	// Latitude
	DTO_FIELD(String, latitude) = "";
	DTO_FIELD_INFO(latitude) {
		info->description = ZH_WORDS_GETTER("waybill.field.latitude");
	}

	// Pound weight
	DTO_FIELD(Float64, poundWeight) = 0.0;
	DTO_FIELD_INFO(poundWeight) {
		info->description = ZH_WORDS_GETTER("waybill.field.poundWeight");
	}

	// Upload time, format yyyy-MM-dd HH:mm:ss
	DTO_FIELD(String, operateTime) = "2026-11-22 10:00:00";
	DTO_FIELD_INFO(operateTime) {
		info->description = ZH_WORDS_GETTER("waybill.field.operateTime");
		info->required = true;
	}

public:
	/**
	 * Validate the request parameters before the business logic runs.
	 * @return an empty string when the parameters are valid, otherwise the error message
	 */
	std::string validate()
	{
		if (!waybillId || waybillId <= 0)
			return "waybillId invalidate.";
		if (!type || (type != 1 && type != 2))
			return "type invalidate.";
		if (!attachment || attachment->empty())
			return "attachment invalidate.";
		if (!operateTime || operateTime->empty())
			return "operateTime invalidate.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_ADD_LOAD_UNLOAD_DTO_
