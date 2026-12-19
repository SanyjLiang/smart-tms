/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/29 17:16:22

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
#include "SerialNumberDAO.h"
#include "SimpleDateTimeFormat.h"
#include "StringUtil.h"
#include <sstream>
#include <iomanip>

namespace
{
	// Read the format column of one serial number generator
	class FormatMapper : public Mapper<std::string>
	{
	public:
		std::string mapper(ResultSet* resultSet) const override
		{
			return std::string(resultSet->getString("format"));
		}
	};
}

std::string SerialNumberDAO::buildNumber(const std::string& format, long long number)
{
	std::string result = format;
	// Replace the date parts
	std::string year = SimpleDateTimeFormat::format("%Y");
	std::string month = SimpleDateTimeFormat::format("%m");
	std::string day = SimpleDateTimeFormat::format("%d");
	StringUtil::replace(&result, "[yyyy]", year);
	StringUtil::replace(&result, "[mm]", month);
	StringUtil::replace(&result, "[dd]", day);
	// Replace the sequence part, the width is defined by the number of n
	std::string::size_type begin = result.find("[n");
	if (begin == std::string::npos)
		return result;
	std::string::size_type end = result.find(']', begin);
	if (end == std::string::npos)
		return result;
	int width = static_cast<int>(end - begin - 1);
	std::ostringstream sequence;
	sequence << std::setw(width) << std::setfill('0') << number;
	result = result.replace(begin, end - begin + 1, sequence.str());
	return result;
}

std::string SerialNumberDAO::nextNumber(uint64_t serialNumberId)
{
	// Increase the counter atomically, LAST_INSERT_ID(expr) keeps the value in the session
	string sql = "UPDATE t_serial_number SET last_number = LAST_INSERT_ID(IFNULL(last_number, 0) + 1), "
		"last_time = NOW() WHERE serial_number_id = ?";
	if (sqlSession->executeUpdate(sql, "%ull", serialNumberId) != 1)
		return "";
	uint64_t number = sqlSession->executeQueryNumerical("SELECT LAST_INSERT_ID()");
	// Read the format of this generator
	string query = "SELECT format FROM t_serial_number WHERE serial_number_id = ?";
	std::list<std::string> formats = sqlSession->executeQuery<std::string>(query, FormatMapper(), "%ull", serialNumberId);
	if (formats.empty())
		return "";
	return buildNumber(formats.front(), static_cast<long long>(number));
}
