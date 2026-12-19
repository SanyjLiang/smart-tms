/*
 Copyright Zero One Star. All rights reserved.

 @Author: PiPi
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
#include "DriverWaybillController.h"
#include "service/driver/waybill/DriverWaybillService.h"

DriverWaybillPageJsonVO::Wrapper DriverWaybillController::execDriverWaybills(const DriverWaybillQuery::Wrapper& query, const PayloadDTO& authPayload)
{
    auto jvo = DriverWaybillPageJsonVO::createShared();
    if (!query) { jvo->init(nullptr, RS_PARAMS_INVALID); return jvo; }
    const auto error = query->validate();
    if (!error.empty()) { jvo->init(nullptr, RS_PARAMS_INVALID); jvo->message = error; return jvo; }
    jvo->success(DriverWaybillService().queryPage(query, authPayload));
    return jvo;
}
