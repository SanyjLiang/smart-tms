/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhufu
 @Date: 2026/11/21 10:00:00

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
#include "VehicleController.h"
#include "service/zhufu/VehicleService.h"

namespace
{
	// Upper bound of page size, keeps a single query from pulling too many rows.
	const uint64_t MAX_PAGE_SIZE = 100;

	// Length limit of a multi-select filter such as "1,2,3".
	const size_t MAX_INT_LIST_LENGTH = 64;

	// A database primary key must be a plain positive integer.
	// The column is bigint unsigned, a snowflake id has 19 digits, so the upper
	// bound has to cover the full uint64 range (20 digits) instead of 18.
	bool isPositiveInteger(const std::string& value)
	{
		if (value.empty() || value.size() > 20)
		{
			return false;
		}
		for (size_t i = 0; i < value.size(); i++)
		{
			if (value[i] < '0' || value[i] > '9')
			{
				return false;
			}
		}
		return true;
	}

	// A multi-select filter must be empty or a comma separated list of digits.
	bool isValidIntList(const oatpp::String& value)
	{
		if (!value)
		{
			return true;
		}
		std::string text = value.getValue({});
		if (text.size() > MAX_INT_LIST_LENGTH)
		{
			return false;
		}
		bool hasDigit = false;
		for (size_t i = 0; i < text.size(); i++)
		{
			char one = text[i];
			if (one >= '0' && one <= '9')
			{
				hasDigit = true;
				continue;
			}
			// commas and spaces are the only allowed separators
			if (one == ',' || one == ' ')
			{
				continue;
			}
			return false;
		}
		return text.empty() || hasDigit;
	}
}

GetVehicleListPageJsonVO::Wrapper VehicleController::execQueryVehicleList(const GetVehicleListQuery::Wrapper& query, const PayloadDTO& payload)
{
	auto jvo = GetVehicleListPageJsonVO::createShared();

	// The caller must belong to an enterprise, otherwise the data scope cannot be limited.
	const uint64_t enterpriseId = static_cast<uint64_t>(payload.getEnterpriseId());
	if (enterpriseId == 0)
	{
		jvo->init(nullptr, RS_FORBIDDEN);
		return jvo;
	}

	// Parameter validation: page index and page size must be positive.
	if (!query
		|| query->pageIndex.getValue(0) < 1
		|| query->pageSize.getValue(0) < 1)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}
	// Clamp an oversized page size instead of rejecting the request.
	if (query->pageSize.getValue(MAX_PAGE_SIZE) > MAX_PAGE_SIZE)
	{
		query->pageSize = MAX_PAGE_SIZE;
	}
	// Multi-select filters ("1,2,3") only accept digits and separators.
	if (!isValidIntList(query->business_mode) || !isValidIntList(query->audit_status))
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	try
	{
		auto result = VehicleService().queryVehicleList(query, enterpriseId);
		if (result)
		{
			jvo->success(result);
		}
		else
		{
			jvo->fail(nullptr);
		}
	}
	catch (const std::exception& e)
	{
		// Never leak a raw 500 page to the client.
		OATPP_LOGE("VehicleController", "queryVehicleList failed: %s", e.what());
		jvo->init(nullptr, RS_SERVER_ERROR);
	}
	return jvo;
}

GetVehicleDetailJsonVO::Wrapper VehicleController::execQueryVehicleDetail(const String& vehicleId, const PayloadDTO& payload)
{
	auto jvo = GetVehicleDetailJsonVO::createShared();

	// The caller must belong to an enterprise, otherwise the data scope cannot be limited.
	const uint64_t enterpriseId = static_cast<uint64_t>(payload.getEnterpriseId());
	if (enterpriseId == 0)
	{
		jvo->init(nullptr, RS_FORBIDDEN);
		return jvo;
	}

	// Parameter validation: the id is required and must be a positive integer.
	std::string idValue = vehicleId ? vehicleId.getValue({}) : std::string();
	if (!isPositiveInteger(idValue))
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	try
	{
		std::int64_t vehicleId = std::stoll(idValue);
		auto result = VehicleService().queryVehicleDetail(vehicleId, enterpriseId);
		if (result)
		{
			jvo->success(result);
		}
		else
		{
			// Vehicle not found (or already soft-deleted).
			jvo->fail(nullptr);
		}
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("VehicleController", "queryVehicleDetail failed: %s", e.what());
		jvo->init(nullptr, RS_SERVER_ERROR);
	}
	return jvo;
}
