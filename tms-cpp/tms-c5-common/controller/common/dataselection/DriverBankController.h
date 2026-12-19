#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Serendipity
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
#ifndef _DRIVER_BANK_CONTROLLER_
#define _DRIVER_BANK_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/query/common/dataselection/DriverBankQuery.h"
#include "domain/dto/common/dataselection/DriverBankDTO.h"
#include "domain/vo/common/dataselection/DriverBankVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("driver_bank_select.tags.t1")

DriverBankJsonVO::Wrapper createDriverBankTestData();

class DriverBankController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(DriverBankController);
public:
    // The driverId example is documentation only.
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("driver_bank_select.query-all.summary"),
        queryDriverBank,
        DriverBankJsonVO::Wrapper,
        API_TAG,
        API_DEF_QUERY_PARAM_BUILD(DriverBankQuery);
        info->queryParams["driverId"].addExample("default", oatpp::Int64(1));
        info->responses[Status::CODE_200].addExample("success", createDriverBankTestData());
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-driver-bank", queryDriverBank, DriverBankQuery, execQueryDriverBank(query, authObject->getPayload()));

private:
    DriverBankJsonVO::Wrapper execQueryDriverBank(const DriverBankQuery::Wrapper& query, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_DRIVER_BANK_CONTROLLER_
