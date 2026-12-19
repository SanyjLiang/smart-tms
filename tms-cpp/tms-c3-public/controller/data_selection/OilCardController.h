/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/29 20:20:00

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
#ifndef _OIL_CARD_CONTROLLER_
#define _OIL_CARD_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/data_selection/OilCardQuery.h"
#include "domain/dto/data_selection/OilCardDTO.h"
#include "domain/vo/data_selection/OilCardVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("data_selection.tag")

class OilCardController : public oatpp::web::server::api::ApiController
{
	// 声明本控制器的访问入口
	API_ACCESS_DECLARE(OilCardController);
public: // Endpoint definition
	// 查询司机油卡名称列表，供下拉使用（只按司机过滤）
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("oil-card.query-all.summary"), queryOilCardNameList, OilCardQuery, OilCardNameListJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-oil-card", queryOilCardNameList, OilCardQuery, execQueryNameList(query, authObject->getPayload()));
private: // Endpoint implementation
	// 先校验参数，再交给 service 查询
	OilCardNameListJsonVO::Wrapper execQueryNameList(const OilCardQuery::Wrapper& query, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_OIL_CARD_CONTROLLER_
