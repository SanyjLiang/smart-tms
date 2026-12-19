#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/12/01 17:39:36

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
#ifndef _NOTICE_CONTROLLER_
#define _NOTICE_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/notice/noticeDTO.h"
#include "domain/vo/notice/noticeVO.h"
#include "domain/query/notice/NoticeQuery.h"
#include "domain/vo/notice/NoticePageVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

#define API_TAG ZH_WORDS_GETTER("notice.tag")

class NoticeController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(NoticeController);
public:
	// Define the notice detail endpoint and its required noticeId query parameter.
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("notice.noticeDetail"),
		NoticeDetail,
		NoticeDetailJsonVO::Wrapper,
		API_TAG,
		info->queryParams["noticeId"].description = ZH_WORDS_GETTER("notice.field.noticeId");
        info->queryParams["noticeId"].required = true;
	);
	API_HANDLER_ENDPOINT_AUTH(
		API_M_GET,
		"/app/common/notice/query-one",
		NoticeDetail,
		QUERY(UInt64, noticeId),
		execNoticeDetail(noticeId)
	);

	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("notice.page.summary"),
		queryNoticePage,
		NoticeQuery,
		NoticePageJsonVO::Wrapper,
		API_TAG
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(
		API_M_GET,
		"/app/common/notice/query-all",
		queryNoticePage,
		NoticeQuery,
		execQueryNoticePage(query)
	);
private:
	NoticeDetailJsonVO::Wrapper execNoticeDetail(const UInt64& noticeId);
	NoticePageJsonVO::Wrapper execQueryNoticePage(
		const NoticeQuery::Wrapper& query
	);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController) //<- End Codegen

#endif // _NOTICE_CONTROLLER_
