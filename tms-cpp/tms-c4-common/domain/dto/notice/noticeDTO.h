#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 10:59:38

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
class NoticeListDTO : public oatpp::DTO
{
    DTO_INIT(NoticeListDTO, DTO);
    DTO_FIELD(UInt64, noticeTypeId);
    DTO_FIELD(String, author);
    //通知编号
    API_DTO_FIELD_DEFAULT(UInt64, noticeId, ZH_WORDS_GETTER("notice.field.noticeId"));
    //标题
    API_DTO_FIELD_DEFAULT(String, title, ZH_WORDS_GETTER("notice.field.title"));
    //发布时间
    API_DTO_FIELD_DEFAULT(String, publishTime, ZH_WORDS_GETTER("notice.field.publishTime"));
};

class NoticeDetailDTO : public NoticeListDTO
{
    DTO_INIT(NoticeDetailDTO, NoticeListDTO);
    API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("notice.field.publisherName"));
    API_DTO_FIELD_DEFAULT(String, contentText, ZH_WORDS_GETTER("notice.field.content"));
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_NOTICE_DTO_

