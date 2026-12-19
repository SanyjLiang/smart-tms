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
#ifndef C4_COMMON_NOTICE_QUERY_H
#define C4_COMMON_NOTICE_QUERY_H

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class NoticeQuery : public PageQuery
{
    DTO_INIT(NoticeQuery, PageQuery);

    DTO_FIELD(String, title);
    DTO_FIELD(UInt64, noticeTypeId);

    // 1: platform, 2: driver.
    DTO_FIELD(Int32, noticePushType);
    DTO_FIELD_INFO(noticePushType) {
        info->description = ZH_WORDS_GETTER("notice.field.app_type");
        info->required = true;
    }

public:
    std::string validate() const
    {
        if (!noticePushType ||
            (noticePushType.getValue(0) != 1 &&
             noticePushType.getValue(0) != 2))
        {
            return "noticePushType is required and must be 1 or 2.";
        }

        if (pageIndex.getValue(0) == 0)
            return "pageIndex must be greater than 0.";

        if (pageSize.getValue(0) == 0)
            return "pageSize must be greater than 0.";

        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // C4_COMMON_NOTICE_QUERY_H
