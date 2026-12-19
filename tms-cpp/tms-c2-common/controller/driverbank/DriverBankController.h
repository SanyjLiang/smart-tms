#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/20 16:00:00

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
#ifndef _DRIVER_BANK_CONTROLLER_H_
#define _DRIVER_BANK_CONTROLLER_H_

#include "ApiHelper.h"
#include "ServerInfo.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/driverbank/DriverBankQuery.h"
#include "domain/vo/driverbank/DriverBankNameVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("data-selection.tag")

/**
 * Driver bank card query endpoints for the mobile side.
 */
class DriverBankController : public oatpp::web::server::api::ApiController
{
	// Declare controller access entry
	API_ACCESS_DECLARE(DriverBankController);
public:
	// Endpoint info: query driver bank card name list by condition
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("data-selection.driver-bank.summary"),
		queryDriverBankNameList, DriverBankQuery, DriverBankNameVOListVO::Wrapper, API_TAG);
	// Endpoint binding
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-driver-bank", queryDriverBankNameList,
		DriverBankQuery, execQueryDriverBankNameList(query, authObject->getPayload().getEnterpriseId()));
private:
	// Execute driver bank card name list query, implemented in the cpp file
	DriverBankNameVOListVO::Wrapper execQueryDriverBankNameList(const DriverBankQuery::Wrapper& query, int64_t enterpriseId);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_DRIVER_BANK_CONTROLLER_H_
