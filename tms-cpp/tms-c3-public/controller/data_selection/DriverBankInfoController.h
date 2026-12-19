#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:49:34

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
#ifndef _BANKNAME_CONTROLLER_
#define _BANKNAME_CONTROLLER_

#include "domain/dto/data_selection/DriverBankInfoDTO.h"
#include "domain/vo/data_selection/DriverBankInfoVO.h"
#include "domain/query/data_selection/DriverBankInfoQuery.h"
#include "dao/DriverBankInfoMapper.h"
#include "dao/DriverBankInfoDAO.h"
#include "domain/vo/BaseJsonVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("data_selection.tag")

/**
 * Controller of the driver bank name list interface.
 */
class DriverBankInfoController : public oatpp::web::server::api::ApiController {
	API_ACCESS_DECLARE(DriverBankInfoController);

public:
	// Query the driver bank name list			// 👇上一个是网站接口标题注释，下一个是网站接口路径					// 👇需要查询字段
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("data_selection.driverBankInfo.summary"), driverBankInfoList, DriverBankInfoQuery, BankCardOptionVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-driver-bank", driverBankInfoList, DriverBankInfoQuery, execQueryDriverBankInfos(query, authObject->getPayload()));
private:
	BankCardOptionVO::Wrapper execQueryDriverBankInfos(const DriverBankInfoQuery::Wrapper &query, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // _BANKNAME_CONTROLLER_
