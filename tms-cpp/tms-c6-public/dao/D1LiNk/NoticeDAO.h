/*
 Copyright Zero One Star. All rights reserved.

 @Author: D1LiNk
 @Date: 2026/11/28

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
#pragma once

#include "domain/do/zhufu/t_noticeDO.h"
#include <cstdint>
#include <string>

enum class NoticeAudience : int32_t
{
    Platform = 1,
    Driver = 2,
};

class D1NoticeDAO
{
public:
    // Select one visible notice and record the view (counters and access information).
    PtrNoticeDO queryAndRecordView(uint64_t noticeId, uint64_t enterpriseId,
                                  NoticeAudience audience, uint64_t userId,
                                  const std::string& ip, const std::string& userAgent);
};
