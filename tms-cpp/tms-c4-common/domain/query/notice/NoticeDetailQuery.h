#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhouhongyu
 @Date: 2026/11/27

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
#ifndef C4_COMMON_NOTICE_DETAIL_QUERY_H
#define C4_COMMON_NOTICE_DETAIL_QUERY_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class NoticeDetailQuery : public oatpp::DTO
{
    DTO_INIT(NoticeDetailQuery, DTO);

    DTO_FIELD(UInt64, noticeId);
    DTO_FIELD_INFO(noticeId) {
        info->description = ZH_WORDS_GETTER("notice.field.noticeId");
        info->required = true;
    }

public:
    std::string validate() const
    {
        if (!noticeId || noticeId.getValue(0) <= 0)
            return "noticeId must be greater than 0.";

        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // C4_COMMON_NOTICE_DETAIL_QUERY_H
