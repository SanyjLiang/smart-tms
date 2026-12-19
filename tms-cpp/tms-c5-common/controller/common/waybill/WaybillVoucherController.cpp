/*
 Copyright Zero One Star. All rights reserved.

 @Author: R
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
#include "WaybillVoucherController.h"
#include "service/common/waybill/WaybillVoucherService.h"
#include "service/systemlog/SystemLogService.h"

WaybillVoucherPageJsonVO::Wrapper WaybillVoucherController::execQueryList(const WaybillVoucherQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto jvo = WaybillVoucherPageJsonVO::createShared();
    if (!query) { jvo->init(nullptr, RS_PARAMS_INVALID); return jvo; }
    const auto error = query->validate();
    if (!error.empty()) { jvo->init(nullptr, RS_PARAMS_INVALID); jvo->message = error; return jvo; }
    jvo->success(WaybillVoucherService().queryPage(query, payload));
    return jvo;
}

WaybillVoucherJsonVO::Wrapper WaybillVoucherController::execQueryDetail(const WaybillVoucherDetailQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto jvo = WaybillVoucherJsonVO::createShared();
    if (!query) { jvo->init(nullptr, RS_PARAMS_INVALID); return jvo; }
    const auto error = query->validate();
    if (!error.empty()) { jvo->init(nullptr, RS_PARAMS_INVALID); jvo->message = error; return jvo; }
    const auto data = WaybillVoucherService().queryDetail(query, payload);
    if (!data) { jvo->fail(nullptr); return jvo; }
    jvo->success(data);
    return jvo;
}

LoadUnloadEditJsonVO::Wrapper WaybillVoucherController::execAddVoucher(const WaybillVoucherAddDTO::Wrapper& dto, const PayloadDTO& payload)
{
    auto jvo = LoadUnloadEditJsonVO::createShared();
    if (!dto) { jvo->init(nullptr, RS_PARAMS_INVALID); jvo->message = "body is required."; return jvo; }
    const auto error = dto->validate();
    if (!error.empty()) { jvo->init(nullptr, RS_PARAMS_INVALID); jvo->message = error; return jvo; }
    const auto record = WaybillVoucherService().addVoucher(dto, payload);
    if (!record) {
        SystemLogService().addOperateLog(payload, u8"\u8FD0\u5355", u8"\u65B0\u589E\u88C5/\u5378\u8D27\u8BB0\u5F55", "/app/common/waybill/add-load-unload", "POST", std::string(), false, "add load/unload record failed");
        jvo->fail(nullptr);
        return jvo;
    }
    jvo->success(record);
    // Report the operation to the system log service
    SystemLogService().addOperateLog(payload, u8"\u8FD0\u5355", u8"\u65B0\u589E\u88C5/\u5378\u8D27\u8BB0\u5F55", "/app/common/waybill/add-load-unload", "POST", std::string(), true, std::string());
    try { SystemLogService().addDataTracerLog(payload, 6, static_cast<uint64_t>(record->waybillId.getValue(0)), 1, u8"\u65B0\u589E\u88C5/\u5378\u8D27\u8BB0\u5F55"); } catch (...) {}
    return jvo;
}
