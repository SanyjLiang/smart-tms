#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: Qiling
 @Date: 2026/11/28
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
#ifndef _NOTICE_DETAIL_CONTROLLER_H_
#define _NOTICE_DETAIL_CONTROLLER_H_
#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/common/notice/NoticeDetailVO.h"
#include "domain/dto/PayloadDTO.h"
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("notice.tag")
class NoticeDetailController : public oatpp::web::server::api::ApiController
{
	// Construct endpoint object and authorization handler
	API_ACCESS_DECLARE(NoticeDetailController);
public: // Endpoints
	// View notice detail for the current employee
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("notice.query-one.summary"), viewNotice, NoticeDetailJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(UInt64, "noticeId", ZH_WORDS_GETTER("notice.field.id"), 1, true);
	);
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/common/notice/query-one", viewNotice, QUERY(UInt64, noticeId), executeViewNotice(noticeId, authObject->getPayload()));
private: // Endpoint executors
	// Execute notice detail query
	NoticeDetailJsonVO::Wrapper executeViewNotice(const UInt64& noticeId, const PayloadDTO& payload);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_NOTICE_DETAIL_CONTROLLER_H_
