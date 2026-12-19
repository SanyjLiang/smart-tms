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

#include <string>
#include "domain/query/D1LiNk/NoticeDetailQuery.h"
#include "domain/dto/D1LiNk/NoticeDetailDTO.h"

class PayloadDTO;

class D1NoticeService
{
public:
    // Get one notice visible to the reader and record the view.
    // Returns an empty pointer when the notice is not visible to the reader.
    NoticeDetailDTO::Wrapper getDetail(const NoticeDetailQuery::Wrapper& query, const PayloadDTO& payload,
        const std::string& ip, const std::string& userAgent) const;
};
