/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/29 20:20:00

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
#include "OilCardController.h"
#include "service/data_selection/OilCardService.h"

OilCardNameListJsonVO::Wrapper OilCardController::execQueryNameList(const OilCardQuery::Wrapper& query, const PayloadDTO& payload)
{
	auto jvo = OilCardNameListJsonVO::createShared();

	// 参数校验：driverId 必填且必须是正整数，enterpriseId 不能为负
	if (!query || !query->driverId)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}
	if (static_cast<int64_t>(*query->driverId) <= 0)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}
	if (query->enterpriseId && static_cast<int64_t>(*query->enterpriseId) < 0)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	// enterpriseId 从 Token 里取，调用方换不了企业
	try
	{
		auto list = OilCardService().listByDriver(query, payload.getEnterpriseId());
		jvo->success(list);
	}
	catch (const std::exception& e)
	{
		jvo->init(nullptr, ResultStatus(e.what(), RS_SERVER_ERROR.getCode()));
	}
	return jvo;
}
