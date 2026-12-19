#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Your Name
 @Date: 2026/11/20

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
#ifndef _NAMELIST_CONTROLLER_H_
#define _NAMELIST_CONTROLLER_H_

#include "domain/query/selection/OilCardNameQuery.h"
#include "domain/query/selection/DriverBankNameQuery.h"
#include "domain/query/selection/EmployeeNameQuery.h"
#include "domain/dto/selection/OilCardNameDTO.h"
#include "domain/dto/selection/DriverBankNameDTO.h"
#include "domain/dto/selection/EmployeeNameDTO.h"
#include "domain/vo/selection/NameListVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("selection.tag")

/**
 * Controller for dropdown name list interfaces.
 * Only interface definition and Swagger documentation at this stage,
 * no service/dao implementation is required yet.
 */
class NameListController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(NameListController);

public:
	// Query driver oil card name list by condition
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("namelist.query-oil-card-names.summary"), queryOilCardNames,
		OilCardNameListJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(OilCardNameQuery);
		info->responses.at(Status::CODE_200).addExample(
			"success", execQueryOilCardNames(OilCardNameQuery::createShared()));
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-oil-card", queryOilCardNames,
		OilCardNameQuery, execQueryOilCardNames(query));

	// Query driver bank card name list by condition
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("namelist.query-driver-bank-names.summary"), queryDriverBankNames,
		DriverBankNameListJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(DriverBankNameQuery);
		info->responses.at(Status::CODE_200).addExample(
			"success", execQueryDriverBankNames(DriverBankNameQuery::createShared()));
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-driver-bank", queryDriverBankNames,
		DriverBankNameQuery, execQueryDriverBankNames(query));

	// Query employee name list by condition
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("namelist.query-employee-names.summary"), queryEmployeeNames,
		EmployeeNameListJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(EmployeeNameQuery);
		info->responses.at(Status::CODE_200).addExample(
			"success", execQueryEmployeeNames(EmployeeNameQuery::createShared()));
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-employee", queryEmployeeNames,
		EmployeeNameQuery, execQueryEmployeeNames(query));

private:
	OilCardNameListJsonVO::Wrapper execQueryOilCardNames(const OilCardNameQuery::Wrapper& query);
	DriverBankNameListJsonVO::Wrapper execQueryDriverBankNames(const DriverBankNameQuery::Wrapper& query);
	EmployeeNameListJsonVO::Wrapper execQueryEmployeeNames(const EmployeeNameQuery::Wrapper& query);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_NAMELIST_CONTROLLER_H_
