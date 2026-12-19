/*
 Copyright Zero One Star. All rights reserved.

 @Author: Wudaotingfeng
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
#include "BankCardEditController.h"
#include "service/driver/bankcard/edit/BankCardEditService.h"
#include "service/systemlog/SystemLogService.h"

BankCardEditJsonVO::Wrapper BankCardEditController::execAddBankCard(const BankCardEditDTO::Wrapper& dto, const PayloadDTO& payload)
{
    auto response = BankCardEditJsonVO::createShared();
    if (!dto) { response->init(nullptr, RS_PARAMS_INVALID); return response; }
    const auto error = dto->validate(false);
    if (!error.empty()) { response->init(nullptr, RS_PARAMS_INVALID); response->message = error; return response; }
    const auto id = BankCardEditService().addBankCard(dto, payload);
    if (id <= 0) {
        SystemLogService().addOperateLog(payload, u8"\u94F6\u884C\u5361", u8"\u6DFB\u52A0\u94F6\u884C\u5361", "/app/platform/driver/bank-card/add", "POST", std::string(), false, "add bank card failed");
        response->fail(nullptr);
        return response;
    }
    dto->bank_id = id;
    response->success(dto);
    SystemLogService().addOperateLog(payload, u8"\u94F6\u884C\u5361", u8"\u6DFB\u52A0\u94F6\u884C\u5361", "/app/platform/driver/bank-card/add", "POST", std::string(), true, std::string());
    return response;
}

BankCardEditJsonVO::Wrapper BankCardEditController::execModifyBankCard(const BankCardEditDTO::Wrapper& dto, const PayloadDTO& payload)
{
    auto response = BankCardEditJsonVO::createShared();
    if (!dto) { response->init(nullptr, RS_PARAMS_INVALID); return response; }
    const auto error = dto->validate(true);
    if (!error.empty()) { response->init(nullptr, RS_PARAMS_INVALID); response->message = error; return response; }
    if (!BankCardEditService().modifyBankCard(dto, payload)) {
        SystemLogService().addOperateLog(payload, u8"\u94F6\u884C\u5361", u8"\u4FEE\u6539\u94F6\u884C\u5361", "/app/platform/driver/bank-card/modify", "POST", std::string(), false, "modify bank card failed");
        response->fail(nullptr);
        return response;
    }
    response->success(dto);
    SystemLogService().addOperateLog(payload, u8"\u94F6\u884C\u5361", u8"\u4FEE\u6539\u94F6\u884C\u5361", "/app/platform/driver/bank-card/modify", "POST", std::string(), true, std::string());
    return response;
}
