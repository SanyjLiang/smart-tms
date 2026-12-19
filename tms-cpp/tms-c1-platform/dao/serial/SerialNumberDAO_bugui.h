#pragma once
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
#ifndef _SERIAL_NUMBER_DAO_BUGUI_H_
#define _SERIAL_NUMBER_DAO_BUGUI_H_

#include "BaseDAO.h"

/**
 * Business number generator backed by t_serial_number.
 * Rule row example: business_name = '¸¶¿îµ¥ºÅ', format = 'TFK[yyyy][mm][dd][nnnn]',
 * rule_type = 'day', init_number = 1, last_number = 21.
 */
class SerialNumberDAO_bugui : public BaseDAO
{
public:
	// Build the next number for the given business name. dateText is yyyyMMdd.
	// Returns an empty string when the rule row is missing.
	std::string nextNumber(const std::string& businessName, const std::string& dateText);
};

#endif // !_SERIAL_NUMBER_DAO_BUGUI_H_
