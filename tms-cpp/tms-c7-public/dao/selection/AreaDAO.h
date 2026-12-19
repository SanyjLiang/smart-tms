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
#ifndef _AREA_DAO_
#define _AREA_DAO_

#include "BaseDAO.h"
#include "domain/do/selection/AreaDO.h"
#include <cstdint>
#include <list>
#include <string>
#include <unordered_map>
#include <vector>

/**
 * 地区下拉扁平结果行。
 */
struct AreaChildRow
{
	std::string areaCode;
	std::string areaName;
	std::int32_t subCount = 0;
};

/**
 * 地区表 t_area 的数据访问对象。
 */
class AreaDAO : public BaseDAO
{
public:
	// 按父级编码和可选地区名称关键字查询直属子级地区及各自子级数量。
	std::list<AreaChildRow> selectChildren(const std::string& parentCode, const std::string& areaName);
};

#endif // !_AREA_DAO_
