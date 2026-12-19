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

#ifndef _NOTICE_SERVICE_H_
#define _NOTICE_SERVICE_H_

#include "domain/dto/PayloadDTO.h"
#include "domain/dto/notice/NoticeDTO.h"
#include "domain/query/notice/NoticeQuery.h"

#include <string>

class NoticeService
{
public:
    // List notices visible to the current user.
    NoticePageDTO::Wrapper listNotices(
        const NoticeQuery::Wrapper& query,
        const PayloadDTO& payload);

    // Get a notice visible to the current user and record the view
    NoticeDetailDTO::Wrapper getNoticeDetail(
        uint64_t noticeId,
        const PayloadDTO& payload,
        const std::string& ip,
        const std::string& userAgent);
};

#endif // !_NOTICE_SERVICE_H_
