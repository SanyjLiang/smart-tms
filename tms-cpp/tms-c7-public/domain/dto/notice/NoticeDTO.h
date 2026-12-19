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
#include "domain/dto/PageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 通知公告列表项 DTO。
class NoticeListItemDTO : public oatpp::DTO
{
    DTO_INIT(NoticeListItemDTO, DTO);

    DTO_FIELD(UInt64, noticeId);
    DTO_FIELD_INFO(noticeId)
    {
        info->description = ZH_WORDS_GETTER("notice.field.notice-id");
    }

    DTO_FIELD(String, title);
    DTO_FIELD_INFO(title)
    {
        info->description = ZH_WORDS_GETTER("notice.field.title");
    }

    DTO_FIELD(UInt64, noticeTypeId);
    DTO_FIELD_INFO(noticeTypeId)
    {
        info->description = ZH_WORDS_GETTER("notice.field.notice-type-id");
    }

    DTO_FIELD(String, publishTime);
    DTO_FIELD_INFO(publishTime)
    {
        info->description = ZH_WORDS_GETTER("notice.field.publish-time");
    }

    DTO_FIELD(String, author);
    DTO_FIELD_INFO(author)
    {
        info->description = ZH_WORDS_GETTER("notice.field.author");
    }
};

// 详情复用列表字段，并补充纯文本正文与附件。
class NoticeDetailDTO : public NoticeListItemDTO
{
    DTO_INIT(NoticeDetailDTO, NoticeListItemDTO);

    DTO_FIELD(String, contentText);
    DTO_FIELD_INFO(contentText)
    {
        info->description = ZH_WORDS_GETTER("notice.field.content-text");
    }

    DTO_FIELD(String, attachment);
    DTO_FIELD_INFO(attachment)
    {
        info->description = ZH_WORDS_GETTER("notice.field.attachment");
    }
};

// 通知公告分页列表 DTO。
class NoticePageDTO : public PageDTO<NoticeListItemDTO::Wrapper>
{
    DTO_INIT(NoticePageDTO, PageDTO<NoticeListItemDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
