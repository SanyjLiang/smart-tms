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
#include "WaybillAcceptController.h"
#include "service/driver/waybill/WaybillAcceptService.h"
#include "service/systemlog/SystemLogService.h"

WaybillStatusJsonVO::Wrapper WaybillAcceptController::execAcceptWaybill(const WaybillAcceptDTO::Wrapper& dto, const PayloadDTO& authPayload)
{
    auto jvo = WaybillStatusJsonVO::createShared();
    if (!dto) { jvo->init(nullptr, RS_PARAMS_INVALID); return jvo; }
    const auto error = dto->validate();
    if (!error.empty()) { jvo->init(nullptr, RS_PARAMS_INVALID); jvo->message = error; return jvo; }
    if (!WaybillAcceptService().acceptWaybill(dto, authPayload)) {
        SystemLogService().addOperateLog(authPayload, u8"\u8FD0\u5355", u8"\u63A5\u53D7\u8FD0\u5355", "/app/platform/waybill/accept", "POST", std::string(), false, "accept waybill failed");
        jvo->fail(nullptr);
        return jvo;
    }
    auto data = WaybillStatusDTO::createShared();
    data->waybillId = dto->waybillId;
    data->waybillStatus = 20;
    data->statusName = ZH_WORDS_GETTER("driver-waybill.status.20");
    jvo->success(data);
    SystemLogService().addOperateLog(authPayload, u8"\u8FD0\u5355", u8"\u63A5\u53D7\u8FD0\u5355", "/app/platform/waybill/accept", "POST", std::string(), true, std::string());
    try { SystemLogService().addDataTracerLog(authPayload, 6, std::stoull(dto->waybillId.getValue("")), 2, u8"\u63A5\u53D7\u8FD0\u5355"); } catch (...) {}
    return jvo;
}
