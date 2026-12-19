/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/28 14:10:00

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
#include "BracketController.h"
#include "service/data_selection/BracketService.h"

BracketNamePageJsonVO::Wrapper BracketController::execQueryNameList(const BracketQuery::Wrapper& query, const PayloadDTO& payload)
{
	auto jvo = BracketNamePageJsonVO::createShared();

	// 参数校验：分页范围、关键字长度
	if (!query)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}
	int64_t pageIndex = query->pageIndex ? static_cast<int64_t>(*query->pageIndex) : 1;
	int64_t pageSize = query->pageSize ? static_cast<int64_t>(*query->pageSize) : 10;
	if (pageIndex < 1 || pageSize < 1 || pageSize > 100)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}
	if (query->bracketNo && query->bracketNo->size() > 50)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}
	int64_t vehicleId = query->vehicleId ? static_cast<int64_t>(*query->vehicleId) : 0;
	if (vehicleId < 0)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	// enterpriseId 从 Token 里取
	try
	{
		auto page = BracketService().listNameAll(query, payload.getEnterpriseId());
		jvo->success(page);
	}
	catch (const std::exception& e)
	{
		jvo->init(nullptr, ResultStatus(e.what(), RS_SERVER_ERROR.getCode()));
	}
	return jvo;
}
