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
#ifndef TMS_C6_NOTICE_DETAIL_QUERY_H
#define TMS_C6_NOTICE_DETAIL_QUERY_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class NoticeDetailQuery : public oatpp::DTO
{
    DTO_INIT(NoticeDetailQuery, DTO);

    // Notice id, numeric and required, same as the C8 deployment
    API_DTO_FIELD_REQUIRE(UInt64, noticeId, ZH_WORDS_GETTER("notice.field.noticeId"), true);
};

#include OATPP_CODEGEN_END(DTO)
#endif // TMS_C6_NOTICE_DETAIL_QUERY_H
