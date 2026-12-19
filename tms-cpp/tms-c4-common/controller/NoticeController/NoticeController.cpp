/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2023/02/20 16:29:31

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
#include "domain/query/notice/NoticeDetailQuery.h"
#include "service/notice/NoticeService.h"

NoticeDetailJsonVO::Wrapper NoticeController::execNoticeDetail(const UInt64& noticeId)
{
	auto jvo = NoticeDetailJsonVO::createShared();

	auto query = NoticeDetailQuery::createShared();
	query->noticeId = noticeId;

	const std::string errorMessage = query->validate();
	if (!errorMessage.empty())
	{
		jvo->init(
			nullptr,
			ResultStatus(errorMessage, RS_PARAMS_INVALID.getCode())
		);
		return jvo;
	}

	auto detailData = NoticeService().queryNoticeDetail(query);
	if (!detailData)
	{
		jvo->fail({});
		return jvo;
	}

	jvo->success(detailData);
	return jvo;
}

NoticePageJsonVO::Wrapper NoticeController::execQueryNoticePage(
	const NoticeQuery::Wrapper& query)
{
	auto jvo = NoticePageJsonVO::createShared();

	if (!query)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	const std::string errorMessage = query->validate();
	if (!errorMessage.empty())
	{
		jvo->init(
			nullptr,
			ResultStatus(errorMessage, RS_PARAMS_INVALID.getCode())
		);
		return jvo;
	}

	auto pageData = NoticeService().queryNoticePage(query);
	if (!pageData)
	{
		jvo->fail({});
		return jvo;
	}

	jvo->success(pageData);
	return jvo;
}
