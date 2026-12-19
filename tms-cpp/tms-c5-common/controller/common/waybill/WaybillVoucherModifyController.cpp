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
#include "WaybillVoucherModifyController.h"
#include "service/common/waybill/WaybillVoucherModifyService.h"
#include "service/systemlog/SystemLogService.h"

WaybillVoucherModifyDTO::Wrapper WaybillVoucherModifyController::createRequestExample()
{
    auto dto = WaybillVoucherModifyDTO::createShared();
    dto->voucherId = 9001;
    dto->type = 1;
    dto->attachment = "file/waybill/load-001.jpg";
    dto->location = "Shanghai Port";
    dto->longitude = 121.473701;
    dto->latitude = 31.230416;
    return dto;
}

LoadUnloadEditJsonVO::Wrapper WaybillVoucherModifyController::responseExample()
{
    auto result = LoadUnloadEditJsonVO::createShared();
    auto record = WaybillVoucherDTO::createShared();
    record->voucherId = 9001;
    record->waybillId = 1001;
    record->type = 1;
    record->location = "Shanghai Port";
    record->operateTime = "2026-11-21 10:20:30";
    result->success(record);
    return result;
}

LoadUnloadEditJsonVO::Wrapper WaybillVoucherModifyController::execModifyVoucher(const WaybillVoucherModifyDTO::Wrapper& dto, const PayloadDTO& payload)
{
    auto result = LoadUnloadEditJsonVO::createShared();
    if (!dto) { result->init(nullptr, RS_PARAMS_INVALID); return result; }
    const auto error = dto->validate();
    if (!error.empty()) { result->init(nullptr, RS_PARAMS_INVALID); result->message = error; return result; }
    const auto record = WaybillVoucherModifyService().modifyVoucher(dto, payload);
    if (!record) {
        SystemLogService().addOperateLog(payload, u8"\u8FD0\u5355", u8"\u4FEE\u6539\u88C5/\u5378\u8D27", "/app/common/waybill/modify-load-unload", "POST", std::string(), false, "modify load/unload failed");
        result->fail(nullptr);
        return result;
    }
    result->success(record);
    SystemLogService().addOperateLog(payload, u8"\u8FD0\u5355", u8"\u4FEE\u6539\u88C5/\u5378\u8D27", "/app/common/waybill/modify-load-unload", "POST", std::string(), true, std::string());
    // The bill log needs the waybill id of the saved record
    try { SystemLogService().addDataTracerLog(payload, 6, static_cast<uint64_t>(record->waybillId.getValue(0)), 2, u8"\u4FEE\u6539\u88C5/\u5378\u8D27\u8BB0\u5F55"); } catch (...) {}
    return result;
}
