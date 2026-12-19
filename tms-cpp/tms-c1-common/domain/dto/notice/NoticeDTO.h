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
#ifndef _NOTICE_DTO_
#define _NOTICE_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Notice list row (c8 contract).
 * Table: t_notice
 */
class NoticeListDTO : public oatpp::DTO
{
	DTO_INIT(NoticeListDTO, DTO);
	API_DTO_FIELD_REQUIRE(UInt64, noticeId, ZH_WORDS_GETTER("notice.field.noticeId"), true);
	API_DTO_FIELD_REQUIRE(String, title, ZH_WORDS_GETTER("notice.field.title"), true);
	API_DTO_FIELD_REQUIRE(UInt64, noticeTypeId, ZH_WORDS_GETTER("notice.field.noticeTypeId"), true);
	API_DTO_FIELD_REQUIRE(String, publishTime, ZH_WORDS_GETTER("notice.field.publishTime"), true);
	API_DTO_FIELD_DEFAULT(String, author, ZH_WORDS_GETTER("notice.field.author"));

	NoticeListDTO()
	{
		noticeId = v_uint64(0);
		title = "";
		noticeTypeId = v_uint64(0);
		publishTime = "";
		author = "";
	}
};

/**
 * Notice page data: {pageIndex,pageSize,total,pages,rows}
 */
class NoticePageDTO : public PageDTO<NoticeListDTO::Wrapper>
{
	DTO_INIT(NoticePageDTO, PageDTO<NoticeListDTO::Wrapper>);

	NoticePageDTO()
	{
		pageIndex = v_uint64(1);
		pageSize = v_uint64(10);
		total = v_int64(0);
		pages = v_int64(0);
		rows = oatpp::List<NoticeListDTO::Wrapper>::createShared();
	}
};

/**
 * Notice detail (c8 contract).
 * Table: t_notice
 */
class NoticeDetailDTO : public oatpp::DTO
{
	DTO_INIT(NoticeDetailDTO, DTO);
	API_DTO_FIELD_REQUIRE(UInt64, noticeId, ZH_WORDS_GETTER("notice.field.noticeId"), true);
	API_DTO_FIELD_REQUIRE(String, title, ZH_WORDS_GETTER("notice.field.title"), true);
	API_DTO_FIELD_REQUIRE(UInt64, noticeTypeId, ZH_WORDS_GETTER("notice.field.noticeTypeId"), true);
	API_DTO_FIELD_REQUIRE(String, publishTime, ZH_WORDS_GETTER("notice.field.publishTime"), true);
	API_DTO_FIELD_DEFAULT(String, author, ZH_WORDS_GETTER("notice.field.author"));
	API_DTO_FIELD_REQUIRE(String, contentText, ZH_WORDS_GETTER("notice.field.contentText"), true);
	// c8 uses a single string; multiple t_notice.attachment keys stay comma separated.
	API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("notice.field.attachment"));

	NoticeDetailDTO()
	{
		noticeId = v_uint64(0);
		title = "";
		noticeTypeId = v_uint64(0);
		publishTime = "";
		author = "";
		contentText = "";
		attachment = "";
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_NOTICE_DTO_
