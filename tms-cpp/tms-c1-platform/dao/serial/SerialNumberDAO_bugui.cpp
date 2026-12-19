/*
 Copyright Zero One Star. All rights reserved.

 @Author: bugui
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
#include "stdafx.h"
#include "SerialNumberDAO_bugui.h"
#include "Mapper.h"

namespace
{
	struct SerialRule
	{
		std::string format;
		std::string ruleType;
		std::int64_t initNumber = 1;
		std::int32_t stepRandomRange = 10;
		std::int64_t lastNumber = 0;
		std::string lastDate;	// yyyyMMdd of last_time, empty when last_time is NULL
	};

	class SerialRuleMapper : public Mapper<SerialRule>
	{
	public:
		SerialRule mapper(ResultSet* resultSet) const override
		{
			SerialRule rule;
			rule.format = resultSet->getString(1);
			rule.ruleType = resultSet->getString(2);
			rule.initNumber = resultSet->getInt64(3);
			rule.stepRandomRange = resultSet->getInt(4);
			rule.lastNumber = resultSet->getInt64(5);
			rule.lastDate = resultSet->getString(6);
			return rule;
		}
	};

	// Pad a number with leading zeros to the given width.
	std::string padNumber(std::int64_t number, std::size_t width)
	{
		std::string text = std::to_string(number);
		if (text.size() >= width) return text;
		return std::string(width - text.size(), '0') + text;
	}

	// Replace [yyyy] / [mm] / [dd] / [nnnn] tokens with real values.
	std::string formatNumber(const std::string& pattern, const std::string& dateText, std::int64_t number)
	{
		const std::string year = dateText.substr(0, 4);
		const std::string month = dateText.substr(4, 2);
		const std::string day = dateText.substr(6, 2);

		std::string result;
		std::size_t pos = 0;
		while (pos < pattern.size())
		{
			const std::size_t open = pattern.find('[', pos);
			if (open == std::string::npos)
			{
				result += pattern.substr(pos);
				break;
			}
			result += pattern.substr(pos, open - pos);
			const std::size_t close = pattern.find(']', open);
			if (close == std::string::npos)
			{
				result += pattern.substr(open);
				break;
			}
			const std::string token = pattern.substr(open + 1, close - open - 1);
			if (token == "yyyy") result += year;
			else if (token == "mm") result += month;
			else if (token == "dd") result += day;
			else if (!token.empty() && token.find_first_not_of('n') == std::string::npos)
				result += padNumber(number, token.size());
			else
				result += "[" + token + "]";
			pos = close + 1;
		}
		return result;
	}
}

std::string SerialNumberDAO_bugui::nextNumber(const std::string& businessName, const std::string& dateText)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, businessName);

	// FOR UPDATE keeps two concurrent requests from taking the same number.
	const string sql = "SELECT `format`, rule_type, init_number, step_random_range, last_number,"
		" DATE_FORMAT(last_time, '%Y%m%d') FROM t_serial_number WHERE business_name = ? FOR UPDATE";

	sqlSession->beginTransaction();
	SerialRule rule = sqlSession->executeQueryOne<SerialRule>(sql, SerialRuleMapper(), params);
	if (rule.format.empty())
	{
		sqlSession->rollbackTransaction();
		return "";
	}

	// Same day continues the sequence, a new day restarts from init_number.
	const bool samePeriod = (rule.lastDate == dateText);
	const std::int64_t next = samePeriod ? rule.lastNumber + 1 : rule.initNumber;
	const std::string number = formatNumber(rule.format, dateText, next);

	SqlParams updateParams;
	SQLPARAMS_PUSH(updateParams, "ll", int64_t, next);
	SQLPARAMS_PUSH(updateParams, "s", std::string, businessName);
	const int rows = sqlSession->executeUpdate(
		"UPDATE t_serial_number SET last_number = ?, last_time = NOW() WHERE business_name = ?", updateParams);
	if (rows != 1)
	{
		sqlSession->rollbackTransaction();
		return "";
	}

	sqlSession->commitTransaction();
	return number;
}
