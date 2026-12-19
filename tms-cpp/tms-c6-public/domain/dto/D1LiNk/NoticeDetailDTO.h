#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: D1LiNk
 @Date: 2026/11/21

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
#ifndef TMS_C6_NOTICE_DETAIL_DTO_H
#define TMS_C6_NOTICE_DETAIL_DTO_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * Notice detail, field names and types follow the C8 deployment:
 * noticeTypeId is returned, html body is not part of the contract.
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
    API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("notice.field.attachment"));
};

#include OATPP_CODEGEN_END(DTO)
#endif // TMS_C6_NOTICE_DETAIL_DTO_H
