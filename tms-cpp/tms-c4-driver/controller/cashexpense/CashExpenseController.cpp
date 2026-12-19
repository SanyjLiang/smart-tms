/*
 Copyright Zero One Star. All rights reserved.

 @Author: H-DEAL
 @Date: 2026/11/22 10:00:00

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
#include "CashExpenseController.h"
#include "service/cashexpense/CashExpenseService.h"

namespace
{
    // Build one cash expense record with the default field values.
    // Default values are declared in CashExpenseDTO and used as document examples.
    CashExpenseDTO::Wrapper sampleCashExpense()
    {
        return CashExpenseDTO::createShared();
    }
}

String CashExpenseController::readQueryId(const QueryParams& params)
{
    for (auto& param : params.getAll())
    {
        if (param.first.toString() == "id")
        {
            return param.second.toString();
        }
    }
    return nullptr;
}

CashExpensePageJsonVO::Wrapper CashExpenseController::execQueryAllCashExpense(const CashExpenseQuery::Wrapper& query)
{
    auto jvo = CashExpensePageJsonVO::createShared();
    if (!query)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    // Validate the query conditions before doing any business work.
    std::string errmsg = query->validate();
    if (errmsg != "")
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    try
    {
        jvo->success(CashExpenseService().listAll(query));
    }
    catch (const std::exception& e)
    {
        OATPP_LOGE("CashExpenseController", "Query cash expense list failed: %s", e.what());
        jvo->fail(nullptr);
    }
    return jvo;
}

CashExpenseJsonVO::Wrapper CashExpenseController::execQueryOneCashExpense(const String& id)
{
    auto jvo = CashExpenseJsonVO::createShared();
    if (!id || id->empty())
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    try
    {
        auto result = CashExpenseService().getById(id.getValue(""));
        if (!result)
        {
            jvo->fail(nullptr);
            return jvo;
        }
        jvo->success(result);
    }
    catch (const std::invalid_argument&)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
    }
    catch (const std::exception& e)
    {
        OATPP_LOGE("CashExpenseController", "Query cash expense detail failed: %s", e.what());
        jvo->fail(nullptr);
    }
    return jvo;
}

CashExpenseJsonVO::Wrapper CashExpenseController::execAddCashExpense(const CashExpenseAddDTO::Wrapper& dto,
                                                                    const PayloadDTO& payload)
{
    auto jvo = CashExpenseJsonVO::createShared();
    if (!dto)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    std::string errmsg = dto->validate();
    if (errmsg != "")
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    int64_t createUserId = 0;
    try
    {
        if (!payload.getId().empty())
            createUserId = std::stoll(payload.getId());
    }
    catch (...)
    {
        createUserId = 0;
    }
    std::string createUserName = payload.getUsername();
    if (createUserName.empty())
        createUserName = "Driver";

    try
    {
        auto result = CashExpenseService().addCash(dto, createUserId, createUserName);
        if (!result)
        {
            jvo->fail(nullptr);
            return jvo;
        }
        jvo->success(result);
    }
    catch (const std::invalid_argument&)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
    }
    catch (const std::exception& e)
    {
        OATPP_LOGE("CashExpenseController", "Add cash expense failed: %s", e.what());
        jvo->fail(nullptr);
    }
    return jvo;
}

CashExpenseJsonVO::Wrapper CashExpenseController::execModifyCashExpense(const CashExpenseDTO::Wrapper& dto, const PayloadDTO& payload)
{
    auto jvo = CashExpenseJsonVO::createShared();
    if (!dto)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    // Validate the editable fields before touching the database.
    std::string errmsg = dto->validate();
    if (errmsg != "")
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    // The record must be identified by the ledger id or by the cash pay id.
    const bool hasTabulationId = dto->tabulationId && !dto->tabulationId->empty();
    const bool hasCashPayId = dto->cashpayId && !dto->cashpayId->empty();
    if (!hasTabulationId && !hasCashPayId)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    try
    {
        auto result = CashExpenseService().modifyCash(dto);
        if (!result)
        {
            jvo->fail(nullptr);
            return jvo;
        }
        jvo->success(result);
    }
    catch (const std::invalid_argument&)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
    }
    catch (const std::exception& e)
    {
        OATPP_LOGE("CashExpenseController", "Modify cash expense failed: %s", e.what());
        jvo->fail(nullptr);
    }
    return jvo;
}

CashExpensePageJsonVO::Wrapper CashExpenseController::examplePage()
{
    auto pages = CashExpensePageDTO::createShared();
    pages->pageIndex = 1;
    pages->pageSize = 10;
    pages->total = 2;
    pages->calcPages();
    pages->addData(sampleCashExpense());
    pages->addData(sampleCashExpense());

    auto jvo = CashExpensePageJsonVO::createShared();
    jvo->success(pages);
    return jvo;
}

CashExpenseJsonVO::Wrapper CashExpenseController::exampleDetail()
{
    auto jvo = CashExpenseJsonVO::createShared();
    jvo->success(sampleCashExpense());
    return jvo;
}

CashExpenseAddDTO::Wrapper CashExpenseController::exampleAdd()
{
    return CashExpenseAddDTO::createShared();
}

CashExpenseJsonVO::Wrapper CashExpenseController::exampleAdded()
{
    auto jvo = CashExpenseJsonVO::createShared();
    jvo->success(sampleCashExpense());
    return jvo;
}

CashExpenseDTO::Wrapper CashExpenseController::exampleModify()
{
    auto dto = CashExpenseDTO::createShared();
    dto->cashpayId = "20005";
    dto->tabulationId = "20004";
    return dto;
}
