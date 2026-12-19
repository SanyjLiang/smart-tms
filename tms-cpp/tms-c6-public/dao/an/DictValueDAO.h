#pragma once
#ifndef _DICT_VALUE_DAO_
#define _DICT_VALUE_DAO_
/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/13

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

#include "BaseDAO.h"
#include <list>
#include <string>
#include "domain/do/an/DictValueDO.h"

// Data access of the dictionary tables t_dict_key / t_dict_value
class DictValueDAO : public BaseDAO
{
public:
	// Select the dictionary values of one key code, optionally filtered by value name
	std::list<DictValueDO> selectByKeyCode(const std::string& keyCode,
		const std::string& keyword);
};

#endif // !_DICT_VALUE_DAO_
