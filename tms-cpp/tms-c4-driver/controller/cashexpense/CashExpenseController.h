#pragma once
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
#ifndef _CASHEXPENSE_CONTROLLER_
#define _CASHEXPENSE_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/cashexpense/CashExpenseQuery.h"
#include "domain/dto/cashexpense/CashExpenseDTO.h"
#include "domain/vo/cashexpense/CashExpenseVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("cash-pay.tag")

class CashExpenseController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(CashExpenseController);
public:
    // Interface 1: query cash expense list with conditions and pagination
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("cash-pay.query-all.summary"), queryAllCashExpense,
        CashExpensePageJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(CashExpenseQuery);
        info->description = ZH_WORDS_GETTER("cash-pay.query-all.description");
        info->responses.at(Status::CODE_200).addExample("success", examplePage());
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/driver-cost/query-all-cash-pay", queryAllCashExpense,
        CashExpenseQuery, execQueryAllCashExpense(query));

    // Interface 2: query cash expense detail by tabulation id
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("cash-pay.query-one.summary"), queryOneCashExpense, CashExpenseJsonVO::Wrapper, API_TAG,
        auto& idParam = info->queryParams.add<String>("id");
        idParam.description = ZH_WORDS_GETTER("cash-pay.field.tabulationId");
        idParam.addExample("default", oatpp::String("20004"));
        idParam.required = true;
        info->description = ZH_WORDS_GETTER("cash-pay.query-one.description");
        info->responses.at(Status::CODE_200).addExample("success", exampleDetail());
    );
    API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/driver-cost/query-one-cash-pay", queryOneCashExpense,
        QUERIES(QueryParams, queryParams),
        API_HANDLER_RESP_VO(execQueryOneCashExpense(readQueryId(queryParams)));
    );

    // Interface 3: add a cash expense
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("cash-pay.add.summary"), addCashExpense, CashExpenseJsonVO::Wrapper, API_TAG,
        info->description = ZH_WORDS_GETTER("cash-pay.add.description");
        info->body.addExample("default", exampleAdd());
        info->responses.at(Status::CODE_200).addExample("success", exampleAdded());
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/driver-cost/add-cash-pay", addCashExpense,
        BODY_DTO(CashExpenseAddDTO::Wrapper, dto), execAddCashExpense(dto, authObject->getPayload()));

    // Interface 4: modify a cash expense
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("cash-pay.modify.summary"), modifyCashExpense, CashExpenseJsonVO::Wrapper, API_TAG,
        info->description = ZH_WORDS_GETTER("cash-pay.modify.description");
        info->body.addExample("default", exampleModify());
        info->responses.at(Status::CODE_200).addExample("success", exampleDetail());
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_PUT, "/driver-cost/modify-cash-pay", modifyCashExpense, BODY_DTO(CashExpenseDTO::Wrapper, dto), execModifyCashExpense(dto, authObject->getPayload()));

private:
    CashExpensePageJsonVO::Wrapper execQueryAllCashExpense(const CashExpenseQuery::Wrapper& query);
    CashExpenseJsonVO::Wrapper execQueryOneCashExpense(const String& id);
    CashExpenseJsonVO::Wrapper execAddCashExpense(const CashExpenseAddDTO::Wrapper& dto, const PayloadDTO& payload);
    CashExpenseJsonVO::Wrapper execModifyCashExpense(const CashExpenseDTO::Wrapper& dto, const PayloadDTO& payload);

    // Read the id query parameter manually so that Swagger documents it once.
    static String readQueryId(const QueryParams& params);

    // Swagger request and response examples
    static CashExpensePageJsonVO::Wrapper examplePage();
    static CashExpenseJsonVO::Wrapper exampleDetail();
    static CashExpenseAddDTO::Wrapper exampleAdd();
    static CashExpenseJsonVO::Wrapper exampleAdded();
    static CashExpenseDTO::Wrapper exampleModify();
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)
#endif // _CASHEXPENSE_CONTROLLER_
