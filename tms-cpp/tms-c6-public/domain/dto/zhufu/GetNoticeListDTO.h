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
#ifndef _GET_NOTICE_LIST_DTO_
#define _GET_NOTICE_LIST_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * One row of the notice list, field names follow the C8 deployment.
 */
class GetNoticeListDTO : public oatpp::DTO
{
	DTO_INIT(GetNoticeListDTO, DTO);

	// notice id
	API_DTO_FIELD_REQUIRE(UInt64, noticeId, ZH_WORDS_GETTER("notice.field.noticeId"), true);
	// notice title
	API_DTO_FIELD_REQUIRE(String, title, ZH_WORDS_GETTER("notice.field.title"), true);
	// notice type id
	API_DTO_FIELD_REQUIRE(UInt64, noticeTypeId, ZH_WORDS_GETTER("notice.field.noticeTypeId"), true);
	// publish time
	API_DTO_FIELD_REQUIRE(String, publishTime, ZH_WORDS_GETTER("notice.field.publishTime"), true);
	// author / publisher
	API_DTO_FIELD_DEFAULT(String, author, ZH_WORDS_GETTER("notice.field.author"));
};

/**
 * Paged notice list payload.
 */
class GetNoticeListPageDTO : public PageDTO<GetNoticeListDTO::Wrapper>
{
	DTO_INIT(GetNoticeListPageDTO, PageDTO<GetNoticeListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_GET_NOTICE_LIST_DTO_
