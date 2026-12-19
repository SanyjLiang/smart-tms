#pragma once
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
#ifndef _NOTICE_CONTROLLER_
#define _NOTICE_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/query/zhufu/GetNoticeListQuery.h"
#include "domain/vo/zhufu/GetNoticeListVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("notice.tag")

/**
 * ֪ͨ����ӿڣ����б���
 */
class NoticeController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(NoticeController);
public:
	// * list: GET /notice/query-all?pageIndex=1&pageSize=10
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("notice.query-all.summary"),
		queryNoticeList, GetNoticeListQuery, GetNoticeListPageJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_QUERY_AUTH(
		API_M_GET, "/app/common/notice/query-all", queryNoticeList, GetNoticeListQuery,
		execQueryNoticeList(query, authObject->getPayload()));

private:
	// * list: restricted to the enterprise carried by the token
	GetNoticeListPageJsonVO::Wrapper execQueryNoticeList(const GetNoticeListQuery::Wrapper& query, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_NOTICE_CONTROLLER_
