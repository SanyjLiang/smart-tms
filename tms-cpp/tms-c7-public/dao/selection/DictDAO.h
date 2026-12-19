#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/29 22:05:00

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
#ifndef _DICT_DAO_
#define _DICT_DAO_

#include "BaseDAO.h"
#include "domain/do/selection/DictKeyDO.h"
#include "domain/do/selection/DictValueDO.h"
#include <cstdint>
#include <list>
#include <string>

/**
 * Data access object for dictionary key and value option queries
 * on tables t_dict_key and t_dict_value.
 */
class DictDAO : public BaseDAO
{
public:
	// Query one active dictionary key record by key_code.
	// Populated DO fields: dictKeyId, keyCode, keyName.
	PtrDictKeyDO selectKeyByCode(const std::string& keyCode);

	// Query active dictionary value options for an active parent dict_key_id, ordered by sort and ID.
	// Populated DO fields: dictValueId, dictKeyId, valueCode, valueName, sort.
	std::list<PtrDictValueDO> selectValuesByKeyId(std::uint64_t dictKeyId);

	// 按字典类型编码和可选名称关键字联表查询启用中的字典项列表，按 sort 与 ID 升序排列。
	std::list<PtrDictValueDO> selectOptionsByKeyCode(const std::string& keyCode, const std::string& keyword = "");
};

#endif // !_DICT_DAO_
