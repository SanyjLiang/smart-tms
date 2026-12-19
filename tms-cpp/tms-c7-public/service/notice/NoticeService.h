#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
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

#include "domain/dto/notice/NoticeDTO.h"
#include "domain/query/notice/NoticeQuery.h"
#include <cstdint>

class NoticeService
{
public:
    NoticePageDTO::Wrapper queryAllNotices(
        std::int64_t enterpriseId, const NoticeListQuery& query, std::int64_t employeeId) const;

    NoticeDetailDTO::Wrapper queryNoticeDetail(
        std::int64_t enterpriseId, std::int32_t pushType, std::int64_t employeeId, std::int64_t noticeId) const;
};
