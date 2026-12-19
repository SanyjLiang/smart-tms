#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/26 17:00:00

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
#ifndef _DICT_DAO_H_
#define _DICT_DAO_H_

#include "BaseDAO.h"
#include "domain/do/data_selection/DictValueDO.h"

#include <list>
#include <string>

/**
 * Data access of the dictionary tables t_dict_key / t_dict_value.
 */
class DictDAO : public BaseDAO
{
public:
	// Select the dictionary values of one key code, optionally filtered by name
	std::list<PtrDictValueDO> selectValues(const std::string& keyCode,
		const std::string& keyword);
};

#endif // !_DICT_DAO_H_
