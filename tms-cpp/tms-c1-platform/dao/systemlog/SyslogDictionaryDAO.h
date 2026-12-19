#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Misira
 @Date: 2026/12/12 14:15:00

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
#ifndef _SYSLOG_DICTIONARY_DAO_H_
#define _SYSLOG_DICTIONARY_DAO_H_

#include "BaseDAO.h"

#include <optional>
#include <string>

/**
 * One active entry of the data dictionary.
 * The code is the numeric value used by the remote system log service,
 * the name is the Chinese description.
 */
struct SyslogDictionaryValue
{
	// Numeric code of the dictionary entry, for example "7"
	std::string code;
	// Chinese description of the dictionary entry, for example the bill type
	std::string name;
};

/**
 * Data access of the system log dictionary.
 * The bill type and the operate type of the bill log are maintained by the
 * data dictionary (t_dict_key and t_dict_value), so the business code never
 * hardcodes them.
 */
class SyslogDictionaryDAO : public BaseDAO
{
public:
	/**
	 * Select an active dictionary entry by the dictionary key code and the value name.
	 * @param keyCode: dictionary key code, for example "c1_test_syslog_business_type"
	 * @param valueName: Chinese description of the entry, for example the bill type
	 * @return the entry, or an empty value when it does not exist
	 */
	std::optional<SyslogDictionaryValue> selectDictionaryValue(
		const std::string& keyCode, const std::string& valueName);
};

#endif // !_SYSLOG_DICTIONARY_DAO_H_
