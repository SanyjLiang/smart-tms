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

#ifndef _NOTICE_QUERY_
#define _NOTICE_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class NoticeQuery : public PageQuery
{
    DTO_INIT(NoticeQuery, PageQuery);
	//公告推送类型
    API_DTO_FIELD_REQUIRE(Int32, noticePushType, ZH_WORDS_GETTER("notice.field.noticePushType"), true);
	//公告标题
    API_DTO_FIELD_DEFAULT(String, title, ZH_WORDS_GETTER("notice.query-all.title"));
	//公告类型ID
    API_DTO_FIELD_DEFAULT(UInt64, noticeTypeId, ZH_WORDS_GETTER("notice.field.noticeTypeId"));
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_NOTICE_QUERY_
