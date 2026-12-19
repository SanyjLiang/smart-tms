/*
 Copyright Zero One Star. All rights reserved.

 @Author: Mo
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
#include "BankCardController.h"
#include "service/driver/bankcard/query/BankCardQueryService.h"

BankCardListJsonVO::Wrapper BankCardController::executeQueryList(const PayloadDTO& payload)
{
    auto response = BankCardListJsonVO::createShared();
    const auto data = BankCardQueryService().queryList(payload);
    if (!data) { response->fail(nullptr); return response; }
    response->success(data);
    return response;
}

BankCardJsonVO::Wrapper BankCardController::executeQueryOne(const Int64& bankCardId, const PayloadDTO& payload)
{
    auto response = BankCardJsonVO::createShared();
    if (!bankCardId || bankCardId.getValue(0) <= 0) { response->init(nullptr, RS_PARAMS_INVALID); return response; }
    const auto data = BankCardQueryService().queryOne(bankCardId.getValue(0), payload);
    if (!data) { response->fail(nullptr); return response; }
    response->success(data);
    return response;
}
