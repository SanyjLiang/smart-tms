/*
 Copyright Zero One Star. All rights reserved.

 @Author: youlong
 @Date: 2026/11/22 16:30:00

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
#include "AreaController.h"
#include "service/youlong/AreaService.h"

namespace
{
	// t_area codes are unsigned int, anything outside this range is invalid.
	bool parseAreaCode(const std::string& raw, std::string& out)
	{
		if (raw.empty())
		{
			// Empty parent code means "query top level".
			out = "0";
			return true;
		}
		try
		{
			size_t idx = 0;
			unsigned long value = std::stoul(raw, &idx);
			if (idx != raw.size() || value > 4294967295UL)
			{
				return false;
			}
			out = std::to_string(value);
			return true;
		}
		catch (const std::exception&)
		{
			return false;
		}
	}
}

GetAreaChildrenJsonVO::Wrapper AreaController::execQueryAreaChildren(const String& parentCode)
{
	auto jvo = GetAreaChildrenJsonVO::createShared();

	// Parameter validation: parent code must be a non-negative integer.
	std::string normalizedParent;
	if (!parseAreaCode(parentCode.getValue(""), normalizedParent))
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	try
	{
		auto rows = AreaService().queryChildren(normalizedParent);

		auto list = oatpp::List<AreaDTO::Wrapper>::createShared();
		for (auto& one : rows)
		{
			if (one)
			{
				list->push_back(one);
			}
		}
		jvo->success(list);
	}
	catch (const std::exception& e)
	{
		// Never leak a raw 500 page to the client.
		OATPP_LOGE("AreaController", "queryChildren failed: %s", e.what());
		jvo->init(nullptr, RS_SERVER_ERROR);
	}
	return jvo;
}