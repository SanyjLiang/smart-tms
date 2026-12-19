#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: mooon
 @Date: 2026/11/25 18:00:00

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
#include "domain/dto/PageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)
/**
 * 定义一个公告摘要DTO，包含公告的基本信息。
 */
class NoticeSummaryDTO : public oatpp::DTO
{
    DTO_INIT(NoticeSummaryDTO, DTO);
    //ID
    API_DTO_FIELD_REQUIRE(UInt64, noticeId, ZH_WORDS_GETTER("notice.field.noticeId"), true);
	//标题
    API_DTO_FIELD_REQUIRE(String, title, ZH_WORDS_GETTER("notice.field.title"), true);
	//公告类型ID
    API_DTO_FIELD_REQUIRE(UInt64, noticeTypeId, ZH_WORDS_GETTER("notice.field.noticeTypeId"), true);
	//发布时间
    API_DTO_FIELD_REQUIRE(String, publishTime, ZH_WORDS_GETTER("notice.field.publishTime"), true);
	//作者
    API_DTO_FIELD_DEFAULT(String, author, ZH_WORDS_GETTER("notice.field.author"));
};

class NoticeDetailDTO : public NoticeSummaryDTO
{
    DTO_INIT(NoticeDetailDTO, NoticeSummaryDTO);
	//公告内容
    API_DTO_FIELD_REQUIRE(String, contentText, ZH_WORDS_GETTER("notice.field.contentText"), true);
	//附件
    API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("notice.field.attachment"));
};

class NoticePageDTO : public PageDTO<NoticeSummaryDTO::Wrapper>
{
    DTO_INIT(NoticePageDTO, PageDTO<NoticeSummaryDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_NOTICE_DTO_
