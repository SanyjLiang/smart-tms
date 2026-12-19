#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/20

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

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include <charconv>

#include OATPP_CODEGEN_BEGIN(DTO)

// 公告列表分页及筛选条件查询对象。
class NoticeListQuery : public PageQuery
{
    DTO_INIT(NoticeListQuery, PageQuery);

public:
    static constexpr v_int32 PLATFORM_PUSH_TYPE = 1;
    static constexpr v_int32 DRIVER_PUSH_TYPE = 2;

    DTO_FIELD(Int32, noticePushType);
    DTO_FIELD_INFO(noticePushType)
    {
        info->description = ZH_WORDS_GETTER("notice.field.notice-push-type");
        info->required = true;
    }

    DTO_FIELD(String, title) = "";
    DTO_FIELD_INFO(title)
    {
        info->description = ZH_WORDS_GETTER("notice.field.title");
        info->required = false;
    }

    DTO_FIELD(UInt64, noticeTypeId);
    DTO_FIELD_INFO(noticeTypeId)
    {
        info->description = ZH_WORDS_GETTER("notice.field.notice-type-id");
        info->required = false;
    }

    oatpp::String validate() const
    {
        if (!pageIndex || !pageSize || pageIndex.getValue(0) == 0 || pageSize.getValue(0) == 0)
        {
            return ZH_WORDS_GETTER("selection.error.pagination");
        }
        if (!noticePushType || (noticePushType != PLATFORM_PUSH_TYPE && noticePushType != DRIVER_PUSH_TYPE))
        {
            return ZH_WORDS_GETTER("notice.error.notice-push-type");
        }
        return nullptr;
    }
};

// 公告详情需要调用方传入公告编号。
class NoticeDetailQuery : public oatpp::DTO
{
    DTO_INIT(NoticeDetailQuery, DTO);

    DTO_FIELD(Int64, noticeId);
    DTO_FIELD_INFO(noticeId)
    {
        info->description = ZH_WORDS_GETTER("notice.field.notice-id");
        info->required = true;
    }

    void parseNoticeId(const oatpp::String& value)
    {
        noticeId = nullptr;
        if (value)
        {
            v_int64 id = 0;
            const auto* begin = value->data();
            const auto* end = begin + value->size();
            const auto result = std::from_chars(begin, end, id);
            if (result.ec == std::errc{} && result.ptr == end)
            {
                noticeId = id;
            }
        }
    }

    oatpp::String validate() const
    {
        if (!noticeId || noticeId <= 0)
        {
            return ZH_WORDS_GETTER("notice.error.notice-id");
        }
        return nullptr;
    }
};

#include OATPP_CODEGEN_END(DTO)
