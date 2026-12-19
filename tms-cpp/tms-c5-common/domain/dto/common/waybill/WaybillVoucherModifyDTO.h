#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yi
 @Date: 2026/11/28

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
#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class WaybillVoucherModifyDTO : public oatpp::DTO
{
	DTO_INIT(WaybillVoucherModifyDTO, DTO);

	DTO_FIELD(Int64, voucherId);
	DTO_FIELD_INFO(voucherId) {
		info->description = ZH_WORDS_GETTER("waybill-voucher-modify.field.waybill_voucher_id");
		info->required = true;
	}
	DTO_FIELD(Int32, type);
	DTO_FIELD_INFO(type) {
		info->description = ZH_WORDS_GETTER("waybill-voucher-modify.field.type");
	}
	DTO_FIELD(String, attachment);
	DTO_FIELD_INFO(attachment) {
		info->description = ZH_WORDS_GETTER("waybill-voucher-modify.field.attachment");
	}
	DTO_FIELD(String, sceneAttachment);
	DTO_FIELD_INFO(sceneAttachment) {
		info->description = ZH_WORDS_GETTER("waybill-voucher-modify.field.scene_attachment");
	}
	DTO_FIELD(String, poundListAttachment);
	DTO_FIELD_INFO(poundListAttachment) {
		info->description = ZH_WORDS_GETTER("waybill-voucher-modify.field.pound_list_attachment");
	}
	DTO_FIELD(String, location);
	DTO_FIELD_INFO(location) {
		info->description = ZH_WORDS_GETTER("waybill-voucher-modify.field.location");
	}
	DTO_FIELD(Float64, longitude);
	DTO_FIELD_INFO(longitude) {
		info->description = ZH_WORDS_GETTER("waybill-voucher-modify.field.longitude");
	}
	DTO_FIELD(Float64, latitude);
	DTO_FIELD_INFO(latitude) {
		info->description = ZH_WORDS_GETTER("waybill-voucher-modify.field.latitude");
	}
public:
	// Validate the request body, an empty string means valid.
	std::string validate() const
	{
		auto validAttachmentList = [](const String& value) {
			if (!value || value->empty())
				return true;
			const std::string text = value.getValue({});
			if (text.size() > 2000 || text.front() == ',' || text.back() == ',')
				return false;
			size_t count = 1;
			size_t start = 0;
			for (size_t i = 0; i < text.size(); ++i)
			{
				if (text[i] == ',')
				{
					if (i == start)
						return false;
					++count;
					start = i + 1;
				}
			}
			return count <= 6 && start < text.size();
		};
		if (!voucherId || voucherId.getValue(0) <= 0)
			return "voucherId must be greater than 0.";
		if (!type && !attachment && !sceneAttachment && !poundListAttachment &&
			!location && !longitude && !latitude)
			return "at least one field must be supplied.";
		if (type && type.getValue(0) != 1 && type.getValue(0) != 2 &&
			type.getValue(0) != 101 && type.getValue(0) != 102)
			return "type must be 1, 2, 101 or 102.";
		if (!validAttachmentList(attachment))
			return "attachment must contain at most 6 non-empty file keys and not exceed 2000 characters.";
		if (!validAttachmentList(sceneAttachment))
			return "sceneAttachment must contain at most 6 non-empty file keys and not exceed 2000 characters.";
		if (!validAttachmentList(poundListAttachment))
			return "poundListAttachment must contain at most 6 non-empty file keys and not exceed 2000 characters.";
		if (location && location->size() > 255)
			return "location must not exceed 255 characters.";
		if (longitude && (longitude.getValue(0) < -180 || longitude.getValue(0) > 180))
			return "longitude must be between -180 and 180.";
		if (latitude && (latitude.getValue(0) < -90 || latitude.getValue(0) > 90))
			return "latitude must be between -90 and 90.";
		return "";
	}

};

#include OATPP_CODEGEN_END(DTO)
