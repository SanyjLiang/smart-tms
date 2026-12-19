#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:17:41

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
#ifndef _NOTICE_DTO_
#define _NOTICE_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 通知数据传输对象
 */
class noticeDTO : public oatpp::DTO
{
	DTO_INIT(noticeDTO, DTO);
	// 公告ID
	API_DTO_FIELD_REQUIRE(UInt64, noticeId, ZH_WORDS_GETTER("notice.field.noticeId"), true);
	// 公告标题
	API_DTO_FIELD_REQUIRE(String, title, ZH_WORDS_GETTER("notice.field.title"), true);
	// 公告类型（1 公告，2 动态）
	API_DTO_FIELD_REQUIRE(UInt64, noticeTypeId, ZH_WORDS_GETTER("notice.field.noticeTypeId"), true);
	// 发布时间
	API_DTO_FIELD_REQUIRE(String, publishTime, ZH_WORDS_GETTER("notice.field.publishTime"), true);
	// 发布人
	API_DTO_FIELD_DEFAULT(String, author, ZH_WORDS_GETTER("notice.field.author"));
	// 公告正文
	API_DTO_FIELD_REQUIRE(String, contentText, ZH_WORDS_GETTER("notice.field.contentText"), true);
	// 附件引用
	API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("notice.field.attachment"));
};

/**
 * 通知列表数据传输对象
 */
class noticeListDTO : public oatpp::DTO
{
	DTO_INIT(noticeListDTO, DTO);
	// 通知id
	API_DTO_FIELD_REQUIRE(UInt64, noticeId, ZH_WORDS_GETTER("notice.field.noticeId"), true);
	// 通知标题
	API_DTO_FIELD_REQUIRE(String, title, ZH_WORDS_GETTER("notice.field.title"), true);
	// 公告类型（1 公告，2 动态）
	API_DTO_FIELD_REQUIRE(UInt64, noticeTypeId, ZH_WORDS_GETTER("notice.field.noticeTypeId"), true);
	// 通知发布日期
	API_DTO_FIELD_REQUIRE(String, publishTime, ZH_WORDS_GETTER("notice.field.publishTime"), true);
	// 发布人
	API_DTO_FIELD_DEFAULT(String, author, ZH_WORDS_GETTER("notice.field.author"));
};

/**
 * 通知分页数据传输对象
 */
class noticePageDTO : public PageDTO<noticeListDTO::Wrapper>
{
	DTO_INIT(noticePageDTO, PageDTO<noticeListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_NOTICE_DTO_