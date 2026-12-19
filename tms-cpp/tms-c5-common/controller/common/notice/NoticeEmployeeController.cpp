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
#include "NoticeEmployeeController.h"
#include "service/common/notice/NoticeEmployeeService.h"

NoticePageJsonVO::Wrapper NoticeEmployeeController::executeQueryEmployee(const NoticeEmployeeQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto response = NoticePageJsonVO::createShared();
    if (!query) { response->init(nullptr, RS_PARAMS_INVALID); return response; }
    const auto error = query->validate();
    if (!error.empty()) { response->init(nullptr, RS_PARAMS_INVALID); response->message = error; return response; }
    if (query->noticePushType.getValue(0) != 1)
    {
        response->init(nullptr, RS_FORBIDDEN);
        response->message = "Driver notices are not supported by this employee interface.";
        return response;
    }
    response->success(NoticeEmployeeService().queryPage(query, payload));
    return response;
}
