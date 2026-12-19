#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/13 10:00:00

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
#ifndef _WAYBILL_WAYBILL_DTO_H_
#define _WAYBILL_WAYBILL_DTO_H_

#include "domain/GlobalInclude.h"
#include <stdexcept>
#include <string>
#include <cstdlib>

/**
 * Check whether the text matches the pattern yyyy-MM-dd HH:mm:ss.
 * @param text date time text
 * @return true when the text is a valid date time text
 */
inline bool isValidDateTimeText(const std::string& text)
{
	if (text.size() != 19)
		return false;
	if (text[4] != '-' || text[7] != '-' || text[10] != ' ' || text[13] != ':' || text[16] != ':')
		return false;
	for (size_t index = 0; index < text.size(); ++index)
	{
		if (index == 4 || index == 7 || index == 10 || index == 13 || index == 16)
			continue;
		if (text[index] < '0' || text[index] > '9')
			return false;
	}
	int year = std::stoi(text.substr(0, 4));
	int month = std::stoi(text.substr(5, 2));
	int day = std::stoi(text.substr(8, 2));
	int hour = std::stoi(text.substr(11, 2));
	int minute = std::stoi(text.substr(14, 2));
	int second = std::stoi(text.substr(17, 2));
	if (year < 1970 || month < 1 || month > 12 || day < 1)
		return false;
	static const int DAYS_OF_MONTH[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	int maxDay = DAYS_OF_MONTH[month - 1];
	bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
	if (month == 2 && isLeapYear)
		maxDay = 29;
	if (day > maxDay)
		return false;
	if (hour > 23 || minute > 59 || second > 59)
		return false;
	return true;
}

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Waybill detail payload, keeps the same shape as the common service contract.
 */
class WaybillDetailDTO : public oatpp::DTO
{
	DTO_INIT(WaybillDetailDTO, DTO);

	DTO_FIELD(UInt64, waybillId) = 10001;
	DTO_FIELD_INFO(waybillId) { info->description = ZH_WORDS_GETTER("waybill.field.waybillId"); info->required = true; }

	DTO_FIELD(String, waybillNumber) = "YD202410010001";
	DTO_FIELD_INFO(waybillNumber) { info->description = ZH_WORDS_GETTER("waybill.field.waybillNumber"); info->required = true; }

	DTO_FIELD(Int32, waybillStatus) = 10;
	DTO_FIELD_INFO(waybillStatus) { info->description = ZH_WORDS_GETTER("waybill.field.waybillStatus"); info->required = true; }

	DTO_FIELD(String, routeName) = "Xi'an - Lanzhou";
	DTO_FIELD_INFO(routeName) { info->description = ZH_WORDS_GETTER("waybill.field.routeName"); info->required = true; }

	DTO_FIELD(String, leadSealNumber) = "SEAL-20241005001";
	DTO_FIELD_INFO(leadSealNumber) { info->description = ZH_WORDS_GETTER("waybill.field.leadSealNumber"); info->required = true; }

	DTO_FIELD(String, driverName) = "Zhang San";
	DTO_FIELD_INFO(driverName) { info->description = ZH_WORDS_GETTER("waybill.field.driverName"); info->required = true; }

	DTO_FIELD(String, vehicleNumber) = "ShanA12345";
	DTO_FIELD_INFO(vehicleNumber) { info->description = ZH_WORDS_GETTER("waybill.field.vehicleNumber"); info->required = true; }
};

/**
 * Add load / unload record request body.
 */
class LoadUnloadAddDTO : public oatpp::DTO
{
	DTO_INIT(LoadUnloadAddDTO, DTO);

public:
	void validate()
	{
		if (!waybillId || *waybillId == 0)
			throw std::invalid_argument("waybillId invalidate.");
		if (!type || (*type != 1 && *type != 2))
			throw std::invalid_argument("type invalidate.");
		if (!attachment || attachment->empty())
			throw std::invalid_argument("attachment invalidate.");
		if (!operateTime || operateTime->empty())
			throw std::invalid_argument("operateTime invalidate.");
		if (!isValidDateTimeText(operateTime.getValue("")))
			throw std::invalid_argument("operateTime invalidate.");
	}

public:
	DTO_FIELD(UInt64, waybillId) = 10001;
	DTO_FIELD_INFO(waybillId) { info->description = ZH_WORDS_GETTER("waybill.field.waybillId"); info->required = true; }

	DTO_FIELD(Int32, type) = 1;
	DTO_FIELD_INFO(type) { info->description = ZH_WORDS_GETTER("waybill.field.loadUnloadType"); info->required = true; }

	DTO_FIELD(String, attachment);
	DTO_FIELD_INFO(attachment) { info->description = ZH_WORDS_GETTER("waybill.field.attachment"); info->required = true; }

	DTO_FIELD(String, sceneAttachment);
	DTO_FIELD_INFO(sceneAttachment) { info->description = ZH_WORDS_GETTER("waybill.field.sceneAttachment"); }

	DTO_FIELD(String, poundListAttachment);
	DTO_FIELD_INFO(poundListAttachment) { info->description = ZH_WORDS_GETTER("waybill.field.poundListAttachment"); }

	DTO_FIELD(String, location);
	DTO_FIELD_INFO(location) { info->description = ZH_WORDS_GETTER("waybill.field.location"); }

	DTO_FIELD(String, longitude);
	DTO_FIELD_INFO(longitude) { info->description = ZH_WORDS_GETTER("waybill.field.longitude"); }

	DTO_FIELD(String, latitude);
	DTO_FIELD_INFO(latitude) { info->description = ZH_WORDS_GETTER("waybill.field.latitude"); }

	DTO_FIELD(Float64, poundWeight);
	DTO_FIELD_INFO(poundWeight) { info->description = ZH_WORDS_GETTER("waybill.field.poundListQuantity"); }

	DTO_FIELD(String, operateTime);
	DTO_FIELD_INFO(operateTime) { info->description = ZH_WORDS_GETTER("waybill.field.operateTime"); info->required = true; }
};

/**
 * Modify load / unload record request body.
 */
class LoadUnloadModifyDTO : public LoadUnloadAddDTO
{
	DTO_INIT(LoadUnloadModifyDTO, LoadUnloadAddDTO);

public:
	void validate()
	{
		LoadUnloadAddDTO::validate();
		if (!voucherId || *voucherId <= 0)
			throw std::invalid_argument("voucherId invalidate.");
	}

public:
	DTO_FIELD(Int64, voucherId) = 20001;
	DTO_FIELD_INFO(voucherId) { info->description = ZH_WORDS_GETTER("waybill.field.voucherId"); info->required = true; }
};

/**
 * Modify lead seal number request body.
 */
class ModifyLeadSealDTO : public oatpp::DTO
{
	DTO_INIT(ModifyLeadSealDTO, DTO);

public:
	void validate()
	{
		if (!waybillId || *waybillId == 0)
			throw std::invalid_argument("waybillId invalidate.");
		if (!leadSealNumber || leadSealNumber->empty() || leadSealNumber->size() > 1000)
			throw std::invalid_argument("leadSealNumber invalidate.");
	}

public:
	DTO_FIELD(UInt64, waybillId) = 10001;
	DTO_FIELD_INFO(waybillId) { info->description = ZH_WORDS_GETTER("waybill.field.waybillId"); info->required = true; }

	DTO_FIELD(String, leadSealNumber) = "SEAL-20241005001";
	DTO_FIELD_INFO(leadSealNumber) { info->description = ZH_WORDS_GETTER("waybill.field.leadSealNumber"); info->required = true; }

	DTO_FIELD(String, previousLeadSealNumber);
	DTO_FIELD_INFO(previousLeadSealNumber) { info->description = ZH_WORDS_GETTER("waybill.field.previousLeadSealNumber"); }
};

/**
 * Load / unload record row used by list response.
 */
class LoadUnloadRecordItemDTO : public oatpp::DTO
{
	DTO_INIT(LoadUnloadRecordItemDTO, DTO);

	DTO_FIELD(UInt64, voucherId) = 10001;
	DTO_FIELD_INFO(voucherId) { info->description = ZH_WORDS_GETTER("waybill.field.voucherId"); info->required = true; }

	DTO_FIELD(Int32, type) = 1;
	DTO_FIELD_INFO(type) { info->description = ZH_WORDS_GETTER("waybill.field.loadUnloadType"); info->required = true; }

	DTO_FIELD(String, location) = "Xi'an service area";
	DTO_FIELD_INFO(location) { info->description = ZH_WORDS_GETTER("waybill.field.location"); info->required = true; }

	DTO_FIELD(String, operateTime) = "2024-10-05 09:30:00";
	DTO_FIELD_INFO(operateTime) { info->description = ZH_WORDS_GETTER("waybill.field.operateTime"); info->required = true; }
};

/**
 * Load / unload record list payload.
 */
class LoadUnloadRecordListDTO : public oatpp::DTO
{
	DTO_INIT(LoadUnloadRecordListDTO, DTO);

	DTO_FIELD(List<Object<LoadUnloadRecordItemDTO>>, rows);
	DTO_FIELD_INFO(rows) { info->description = ZH_WORDS_GETTER("waybill.field.recordList"); info->required = true; }
};

/**
 * Load / unload record detail payload.
 */
class LoadUnloadDetailDTO : public oatpp::DTO
{
	DTO_INIT(LoadUnloadDetailDTO, DTO);

	DTO_FIELD(UInt64, voucherId) = 10001;
	DTO_FIELD_INFO(voucherId) { info->description = ZH_WORDS_GETTER("waybill.field.voucherId"); info->required = true; }

	DTO_FIELD(UInt64, waybillId) = 10001;
	DTO_FIELD_INFO(waybillId) { info->description = ZH_WORDS_GETTER("waybill.field.waybillId"); info->required = true; }

	DTO_FIELD(Int32, type) = 1;
	DTO_FIELD_INFO(type) { info->description = ZH_WORDS_GETTER("waybill.field.loadUnloadType"); info->required = true; }

	DTO_FIELD(String, location) = "Xi'an service area";
	DTO_FIELD_INFO(location) { info->description = ZH_WORDS_GETTER("waybill.field.location"); info->required = true; }

	DTO_FIELD(String, longitude) = "108.942217";
	DTO_FIELD_INFO(longitude) { info->description = ZH_WORDS_GETTER("waybill.field.longitude"); }

	DTO_FIELD(String, latitude) = "34.341574";
	DTO_FIELD_INFO(latitude) { info->description = ZH_WORDS_GETTER("waybill.field.latitude"); }

	DTO_FIELD(String, attachment);
	DTO_FIELD_INFO(attachment) { info->description = ZH_WORDS_GETTER("waybill.field.attachment"); info->required = true; }

	DTO_FIELD(String, sceneAttachment);
	DTO_FIELD_INFO(sceneAttachment) { info->description = ZH_WORDS_GETTER("waybill.field.sceneAttachment"); }

	DTO_FIELD(String, poundListAttachment);
	DTO_FIELD_INFO(poundListAttachment) { info->description = ZH_WORDS_GETTER("waybill.field.poundListAttachment"); }

	DTO_FIELD(Float64, poundWeight);
	DTO_FIELD_INFO(poundWeight) { info->description = ZH_WORDS_GETTER("waybill.field.poundListQuantity"); }

	DTO_FIELD(String, operateTime) = "2024-10-05 09:30:00";
	DTO_FIELD_INFO(operateTime) { info->description = ZH_WORDS_GETTER("waybill.field.operateTime"); info->required = true; }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILL_WAYBILL_DTO_H_
