/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yi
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
#include "WaybillSealNumberController.h"
#include "service/common/waybill/WaybillSealNumberService.h"
#include "service/systemlog/SystemLogService.h"

WaybillSealNumberDTO::Wrapper WaybillSealNumberController::createRequestExample()
{
    auto dto = WaybillSealNumberDTO::createShared();
    dto->waybillId = 1001;
    dto->leadSealNumber = "SEAL-20261128-001";
    dto->previousLeadSealNumber = "SEAL-20261128-000";
    return dto;
}

ModifyLeadSealJsonVO::Wrapper WaybillSealNumberController::responseExample()
{
    auto result = ModifyLeadSealJsonVO::createShared();
    auto data = ModifyLeadSealVO::createShared();
    data->waybillId = 1001;
    data->leadSealNumber = "SEAL-20261128-001";
    data->updateTime = "2026-11-28 10:20:30";
    result->success(data);
    return result;
}

ModifyLeadSealJsonVO::Wrapper WaybillSealNumberController::execModifySealNumber(const WaybillSealNumberDTO::Wrapper& dto, const PayloadDTO& payload)
{
    auto result = ModifyLeadSealJsonVO::createShared();
    if (!dto) { result->init(nullptr, RS_PARAMS_INVALID); return result; }
    const auto error = dto->validate();
    if (!error.empty()) { result->init(nullptr, RS_PARAMS_INVALID); result->message = error; return result; }
    std::string updateTime;
    if (!WaybillSealNumberService().modifySealNumber(dto, payload, updateTime)) {
        SystemLogService().addOperateLog(payload, u8"\u8FD0\u5355", u8"\u4FEE\u6539\u94C5\u5C01\u53F7", "/app/common/waybill/modify-lead-seal", "POST", std::string(), false, "modify lead seal number failed");
        result->fail(nullptr);
        return result;
    }
    auto data = ModifyLeadSealVO::createShared();
    data->waybillId = dto->waybillId.getValue(0);
    data->leadSealNumber = dto->leadSealNumber;
    data->updateTime = updateTime;
    result->success(data);
    // Report the operation to the system log service
    SystemLogService().addOperateLog(payload, u8"\u8FD0\u5355", u8"\u4FEE\u6539\u94C5\u5C01\u53F7", "/app/common/waybill/modify-lead-seal", "POST", std::string(), true, std::string());
    try { SystemLogService().addDataTracerLog(payload, 6, static_cast<uint64_t>(dto->waybillId.getValue(0)), 2, u8"\u4FEE\u6539\u94C5\u5C01\u53F7"); } catch (...) {}
    return result;
}
