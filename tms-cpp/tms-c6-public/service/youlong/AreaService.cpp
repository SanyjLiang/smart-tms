/*
 Copyright Zero One Star. All rights reserved.

 @Author: youlong
 @Date: 2026/11/30 20:00:00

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
#include <string>
#include <list>
#include "AreaService.h"
#include "../../dao/youlong/AreaDAO.h"

namespace
{
	// t_area stores area codes as unsigned int, the DO keeps them as strings.
	std::uint32_t toUInt32(const std::string& value)
	{
		if (value.empty())
		{
			return 0;
		}
		try
		{
			return static_cast<std::uint32_t>(std::stoul(value));
		}
		catch (const std::exception&)
		{
			return 0;
		}
	}

	int toInt32(const std::string& value)
	{
		if (value.empty())
		{
			return 0;
		}
		try
		{
			return std::stoi(value);
		}
		catch (const std::exception&)
		{
			return 0;
		}
	}
}

std::list<AreaDTO::Wrapper> AreaService::queryChildren(const std::string& parentCode)
{
	std::list<AreaDTO::Wrapper> result;

	// Fall back to top level when the caller passes an empty parent code.
	std::string effectiveParent = parentCode.empty() ? "0" : parentCode;

	AreaDAO dao;
	std::list<PtrAreaDO> rows = dao.selectByParentCode(effectiveParent);

	for (auto& row : rows)
	{
		if (!row)
		{
			continue;
		}
		auto dto = AreaDTO::createShared();
		dto->areaCode = toUInt32(row->getAreaCode());
		dto->parentCode = toUInt32(row->getParentCode());
		dto->areaName = row->getAreaName();
		dto->fullName = row->getFullName();
		dto->depth = row->getDepth();
		result.emplace_back(dto);
	}
	return result;
}