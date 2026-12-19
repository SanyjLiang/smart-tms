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
#include "NoticeController.h"
#include "service/zhufu/NoticeService.h"
#include <stdexcept>

/*
 * Error grading follows the C8 deployment of the same endpoint so that the two
 * instances of the tms-c8-common cluster answer identically.
 */
GetNoticeListPageJsonVO::Wrapper NoticeController::execQueryNoticeList(const GetNoticeListQuery::Wrapper& query,
	const PayloadDTO& payload)
{
	auto jvo = GetNoticeListPageJsonVO::createShared();

	// noticePushType must be a known push type and present.
	const std::int32_t pushType = query ? static_cast<std::int32_t>(query->noticePushType.getValue(0)) : 0;
	if (!query || (pushType != 1 && pushType != 2) ||
		query->pageIndex.getValue(0) == 0 || query->pageSize.getValue(0) == 0)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}
	// The token decides the data scope: enterprise and the push type of the reader.
	if (payload.getEnterpriseId() == 0 || payload.getUserType() != pushType)
	{
		jvo->init(nullptr, RS_FORBIDDEN);
		return jvo;
	}

	try
	{
		auto result = NoticeService().queryNoticeList(query, payload);
		jvo->success(result);
	}
	catch (const std::invalid_argument&)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
	}
	catch (const std::exception& e)
	{
		// Never leak a raw 500 page to the client.
		OATPP_LOGE("NoticeController", "queryNoticeList failed: %s", e.what());
		jvo->init(nullptr, RS_SERVER_ERROR);
	}
	return jvo;
}
