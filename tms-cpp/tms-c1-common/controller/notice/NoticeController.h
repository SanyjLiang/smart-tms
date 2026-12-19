/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/19

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/
#pragma once
#ifndef _NOTICE_CONTROLLER_
#define _NOTICE_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/notice/NoticeQuery.h"
#include "domain/vo/notice/NoticeVO.h"
#include "domain/dto/PayloadDTO.h"
#include "URIUtil.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("notice.tag")

class NoticeController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(NoticeController);
public:
	// c8 path: GET /app/common/notice/query-all
	ENDPOINT_INFO(noticeQueryAll) {
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("notice.query-all.summary"));
		API_DEF_ADD_AUTH();
		API_DEF_ADD_RSP_JSON_WRAPPER(NoticePageJsonVO);
		API_DEF_ADD_TAG(API_TAG);
		API_DEF_ADD_QUERY_PARAMS(UInt64, "pageIndex", ZH_WORDS_GETTER("notice.field.pageIndex"), v_uint64(1), true);
		API_DEF_ADD_QUERY_PARAMS(UInt64, "pageSize", ZH_WORDS_GETTER("notice.field.pageSize"), v_uint64(5), true);
		API_DEF_ADD_QUERY_PARAMS(UInt64, "noticeTypeId", ZH_WORDS_GETTER("notice.field.noticeTypeIdQuery"), v_uint64(0), false);
		API_DEF_ADD_QUERY_PARAMS(String, "title", ZH_WORDS_GETTER("notice.field.titleQuery"), "", false);
		API_DEF_ADD_QUERY_PARAMS(Int32, "noticePushType", ZH_WORDS_GETTER("notice.field.noticePushType"), v_int32(1), true);
	}
	ENDPOINT(API_M_GET, "/app/common/notice/query-all", noticeQueryAll,
		QUERY(UInt64, pageIndex),
		QUERY(UInt64, pageSize),
		QUERY(UInt64, noticeTypeId, "noticeTypeId", nullptr),
		QUERY(String, title, "title", nullptr),
		QUERY(Int32, noticePushType),
		REQUEST(std::shared_ptr<IncomingRequest>, request), API_HANDLER_AUTH_PARAME) {
		auto query = NoticeQuery::createShared();
		query->pageIndex = pageIndex;
		query->pageSize = pageSize;
		query->noticeTypeId = noticeTypeId;
		// QUERY(String) yields the raw query text; decode it before the DAO uses
		// LOCATE, otherwise Chinese titles arrive as percent-encoded bytes.
		query->title = title ? URIUtil::urlDecode(title.getValue("")).c_str() : nullptr;
		query->noticePushType = noticePushType;
		return createDtoResponse(Status::CODE_200, execNoticeQueryAll(query, authObject->getPayload(), request));
	}

	// c8 path: GET /app/common/notice/query-one
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("notice.query-one.summary"), noticeQueryOne, NoticeDetailJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(UInt64, "noticeId", ZH_WORDS_GETTER("notice.field.noticeId"), v_uint64(10), true););
	ENDPOINT(API_M_GET, "/app/common/notice/query-one", noticeQueryOne, QUERY(UInt64, noticeId),
		REQUEST(std::shared_ptr<IncomingRequest>, request), API_HANDLER_AUTH_PARAME) {
		return createDtoResponse(Status::CODE_200,
			execNoticeQueryOne(noticeId, authObject->getPayload(), request));
	}

private:
	NoticePageJsonVO::Wrapper execNoticeQueryAll(const NoticeQuery::Wrapper& query, const PayloadDTO& payload,
		const std::shared_ptr<IncomingRequest>& request);
	NoticeDetailJsonVO::Wrapper execNoticeQueryOne(const UInt64& noticeId, const PayloadDTO& payload,
		const std::shared_ptr<IncomingRequest>& request);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)
#endif // !_NOTICE_CONTROLLER_
