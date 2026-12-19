#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/21 17:45:38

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
#ifndef _COMPLETE_WAYBILL_DTO_
#define _COMPLETE_WAYBILL_DTO_

#include "../../GlobalInclude.h"
#include <string>

/**
 * Check whether the text matches the pattern yyyy-MM-dd HH:mm:ss.
 * @param text date time text
 * @return true when the text is a valid date time text
 */
inline bool isValidDateTimeText(const std::string& text)
{
	if (text.size() != 19)
		return false;
	// Check the separators first
	if (text[4] != '-' || text[7] != '-' || text[10] != ' ' || text[13] != ':' || text[16] != ':')
		return false;
	// Every other character must be a digit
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
	// Days of each month, February depends on the leap year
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
 * Request body of the endpoint "complete waybill".
 * Field names are kept the same as the columns of table t_waybill.
 */
class CompleteWaybillDTO : public oatpp::DTO
{
	DTO_INIT(CompleteWaybillDTO, DTO);

	// Waybill id, primary key of table t_waybill
	DTO_FIELD(UInt64, waybillId) = 1900000000000000001;
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybillId");
		info->required = true;
	}

	// Complete time, format yyyy-MM-dd HH:mm:ss
	DTO_FIELD(String, completeTime) = "2026-11-21 17:45:38";
	DTO_FIELD_INFO(completeTime) {
		info->description = ZH_WORDS_GETTER("waybill.field.completeTime");
		info->required = true;
	}

public:
	/**
	 * Validate the request parameters before the business logic runs.
	 * @return an empty string when the parameters are valid, otherwise the error message
	 */
	std::string validate()
	{
		if (!waybillId || waybillId.getValue(0) == 0)
			return "waybillId invalidate.";
		if (!completeTime || completeTime->empty())
			return "completeTime invalidate.";
		if (!isValidDateTimeText(*completeTime))
			return "completeTime invalidate.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_COMPLETE_WAYBILL_DTO_
