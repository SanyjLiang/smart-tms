#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: R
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
#ifndef _WAYBILL_VOUCHER_DTO_
#define _WAYBILL_VOUCHER_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Loading/unloading voucher add data transfer object(rows of t_waybill_voucher).
 * Field names are kept the same as the database columns so that the domain
 * models can be converted automatically.
 *
 * The attachment columns store file keys separated by comma, at most 6 keys
 * for each column.
 *
 * The initial values below are also the request examples of the interactive
 * document. Validation always evaluates the effective value, including the
 * initial value used when the client omits a field.
 */
class WaybillVoucherAddDTO : public oatpp::DTO
{
	DTO_INIT(WaybillVoucherAddDTO, DTO);

	// Waybill id
	DTO_FIELD(Int64, waybillId) = 1001;
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.waybill_id");
		info->required = true;
	}

	// Voucher type: 1 loading, 2 unloading, 101 loading container, 102 unloading container
	DTO_FIELD(Int32, type) = 1;
	DTO_FIELD_INFO(type) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.type");
		info->required = true;
	}

	// Voucher attachment file keys, separated by comma
	DTO_FIELD(String, attachment) = "file/2026/11/21/load-001.jpg,file/2026/11/21/load-002.jpg";
	DTO_FIELD_INFO(attachment) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.attachment");
		info->required = true;
	}

	// Driver and vehicle photo file keys, separated by comma
	DTO_FIELD(String, sceneAttachment) = "file/2026/11/21/scene-001.jpg";
	DTO_FIELD_INFO(sceneAttachment) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.scene_attachment");
		info->required = false;
	}

	// Pound list file keys, separated by comma
	DTO_FIELD(String, poundListAttachment) = "file/2026/11/21/pound-001.jpg";
	DTO_FIELD_INFO(poundListAttachment) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.pound_list_attachment");
		info->required = false;
	}

	// Pound list quantity, the weight typed in the mobile page.
	// @TIP: t_waybill_voucher has no such column yet, a new column is needed.
	DTO_FIELD(Float64, poundWeight) = 33.000;
	DTO_FIELD_INFO(poundWeight) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.pound_list_quantity");
		info->required = false;
	}

	// Location name
	DTO_FIELD(String, location) = "Henan Zhengzhou Jinshui Road No.66";
	DTO_FIELD_INFO(location) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.location");
		info->required = false;
	}

	// Longitude
	DTO_FIELD(Float64, longitude) = 113.625328;
	DTO_FIELD_INFO(longitude) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.longitude");
		info->required = false;
	}

	// Latitude
	DTO_FIELD(Float64, latitude) = 34.746611;
	DTO_FIELD_INFO(latitude) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.latitude");
		info->required = false;
	}

	// Administrative area code
	DTO_FIELD(String, adcode) = "410105";
	DTO_FIELD_INFO(adcode) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.adcode");
		info->required = false;
	}

	// Upload time, the current time is used when it is empty
	DTO_FIELD(String, operateTime) = "2026-11-21 10:20:30";
	DTO_FIELD_INFO(operateTime) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.create_time");
		info->required = false;
	}

public:
	// Validate the request body, an empty string means valid.
	std::string validate() const
	{
		auto validAttachmentList = [](const String& value, bool required) {
			if (!value || value->empty())
				return !required;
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
		auto isDate = [](const String& value) {
			if (!value || value->size() != 19)
				return false;
			for (size_t i = 0; i < value->size(); ++i)
			{
				const bool separator = i == 4 || i == 7 || i == 10 || i == 13 || i == 16;
				if (separator)
				{
					const char expected = i == 10 ? ' ' : (i == 13 || i == 16 ? ':' : '-');
					if (value->at(i) != expected)
						return false;
				}
				else if (value->at(i) < '0' || value->at(i) > '9')
					return false;
			}
			return true;
		};
		if (!waybillId || waybillId.getValue(0) <= 0)
			return "waybillId must be greater than 0.";
		const int32_t typeValue = type ? type.getValue(0) : 0;
		if (typeValue != 1 && typeValue != 2 && typeValue != 101 && typeValue != 102)
			return "type must be 1, 2, 101 or 102.";
		if (!validAttachmentList(attachment, true))
			return "attachment must contain 1 to 6 non-empty file keys and not exceed 2000 characters.";
		if (!validAttachmentList(sceneAttachment, false))
			return "sceneAttachment must contain at most 6 non-empty file keys and not exceed 2000 characters.";
		if (!validAttachmentList(poundListAttachment, false))
			return "poundListAttachment must contain at most 6 non-empty file keys and not exceed 2000 characters.";
		if (poundWeight && poundWeight.getValue(0) < 0)
			return "poundWeight must not be negative.";
		if (location && location->size() > 255)
			return "location must not exceed 255 characters.";
		if (longitude && (longitude.getValue(0) < -180 || longitude.getValue(0) > 180))
			return "longitude must be between -180 and 180.";
		if (latitude && (latitude.getValue(0) < -90 || latitude.getValue(0) > 90))
			return "latitude must be between -90 and 90.";
		if (adcode && !adcode->empty())
		{
			const std::string code = adcode.getValue({});
			if (code.size() > 10 || code.find_first_not_of("0123456789") != std::string::npos)
				return "adcode must be a decimal area code.";
		}
		if (operateTime && !operateTime->empty() && !isDate(operateTime))
			return "operateTime must use format YYYY-MM-DD HH:MM:SS.";
		return "";
	}
};

/**
 * Loading/unloading voucher data transfer object, used as the row of the
 * record list and the detail of one record.
 */
class WaybillVoucherDTO : public WaybillVoucherAddDTO
{
	DTO_INIT(WaybillVoucherDTO, WaybillVoucherAddDTO);

	// Voucher primary key
	DTO_FIELD(Int64, voucherId) = 9001;
	DTO_FIELD_INFO(voucherId) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.waybill_voucher_id");
		info->required = true;
	}

	// Voucher type description, computed from the type column
	DTO_FIELD(String, typeName) = ZH_WORDS_GETTER("waybill.voucher.voucher-type.1");
	DTO_FIELD_INFO(typeName) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.type_name");
	}

	// Creator id
	DTO_FIELD(Int64, createUserId) = 3001;
	DTO_FIELD_INFO(createUserId) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.create_user_id");
	}

	// Creator name
	DTO_FIELD(String, createUserName) = "li si";
	DTO_FIELD_INFO(createUserName) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.create_user_name");
	}

	// Creator type: 1 platform, 2 driver
	DTO_FIELD(Int32, createUserType) = 2;
	DTO_FIELD_INFO(createUserType) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.create_user_type");
	}

	// Creator type description, computed from the create_user_type column
	DTO_FIELD(String, createUserTypeDesc) = ZH_WORDS_GETTER("waybill.voucher.creator-type.2");
	DTO_FIELD_INFO(createUserTypeDesc) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.create_user_type_desc");
	}
};

/**
 * Loading/unloading voucher page data transfer object.
 */
class WaybillVoucherPageDTO : public PageDTO<WaybillVoucherDTO::Wrapper>
{
	DTO_INIT(WaybillVoucherPageDTO, PageDTO<WaybillVoucherDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_VOUCHER_DTO_
