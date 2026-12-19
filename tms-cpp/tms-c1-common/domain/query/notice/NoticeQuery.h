#pragma once
#ifndef _NOTICE_QUERY_
#define _NOTICE_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Notice list query (c8 contract).
 *
 * noticePushType is required by the endpoint and is enforced by the controller's
 * QUERY() macro: 1 = platform side, 2 = driver side.
 * noticeTypeId is optional: 1 = notice, 2 = news/dynamic.
 * title is optional and matches t_notice.title with LIKE.
 */
class NoticeQuery : public PageQuery
{
	DTO_INIT(NoticeQuery, PageQuery);
	API_DTO_FIELD_DEFAULT(UInt64, noticeTypeId, ZH_WORDS_GETTER("notice.field.noticeTypeId"));
	API_DTO_FIELD_DEFAULT(String, title, ZH_WORDS_GETTER("notice.field.title"));
	API_DTO_FIELD_REQUIRE(Int32, noticePushType, ZH_WORDS_GETTER("notice.field.noticePushType"), true);
public:
	NoticeQuery()
	{
		this->noticeTypeId = v_uint64(0);
		this->title = "";
		this->noticePushType = v_int32(0);
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_NOTICE_QUERY_
