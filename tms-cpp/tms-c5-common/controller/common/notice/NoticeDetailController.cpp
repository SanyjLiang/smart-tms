/*
 Copyright Zero One Star. All rights reserved.

 @Author: Qiling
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
#include "stdafx.h"
#include <cstdint>
#include <limits>
#include "NoticeDetailController.h"
#include "service/common/notice/NoticeDetailService.h"

NoticeDetailJsonVO::Wrapper NoticeDetailController::executeViewNotice(const UInt64& noticeId, const PayloadDTO& payload)
{
    auto response = NoticeDetailJsonVO::createShared();
    if (!noticeId || noticeId.getValue(0) == 0 ||
        noticeId.getValue(0) > static_cast<uint64_t>((std::numeric_limits<int64_t>::max)()))
    {
        response->init(nullptr, RS_PARAMS_INVALID);
        return response;
    }
    auto data = NoticeDetailService().view(static_cast<int64_t>(noticeId.getValue(0)), payload);
    if (!data)
    {
        response->fail(nullptr);
        response->message = "Notice is unavailable";
        return response;
    }
    response->success(data);
    return response;
}
