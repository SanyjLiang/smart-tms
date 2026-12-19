#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/30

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
#ifndef C4_COMMON_NOTICE_SERVICE_H
#define C4_COMMON_NOTICE_SERVICE_H

#include "domain/dto/notice/NoticePageDTO.h"
#include "domain/query/notice/NoticeDetailQuery.h"
#include "domain/query/notice/NoticeQuery.h"

class NoticeService final
{
public:
    NoticePageDTO::Wrapper queryNoticePage(
        const NoticeQuery::Wrapper& query
    );

    NoticeDetailDTO::Wrapper queryNoticeDetail(
        const NoticeDetailQuery::Wrapper& query
    );
};

#endif // C4_COMMON_NOTICE_SERVICE_H
