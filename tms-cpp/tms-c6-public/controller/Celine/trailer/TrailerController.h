#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/12/01 17:39:36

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
#ifndef _TRAILER_CONTROLLER_H_
#define _TRAILER_CONTROLLER_H_

#include "domain/query/Celine/trailer/TrailerQuery.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/Celine/trailer/TrailerVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

#define API_TAG ZH_WORDS_GETTER("data-selection.tag")


class TrailerController : public oatpp::web::server::api::ApiController{
    API_ACCESS_DECLARE(TrailerController);
public:

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.trailer.summary"), queryNameList, TrailerListJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(TrailerQuery);
        info->description = ZH_WORDS_GETTER("data-selection.trailer.description");
    );
    //查询GET，多个对象query/list前缀
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-trailer", queryNameList, TrailerQuery, execQueryNameList(query));

    private:
    TrailerListJsonVO::Wrapper execQueryNameList(const TrailerQuery::Wrapper& query);
};




#undef API_TAG
#include OATPP_CODEGEN_END(ApiController) //<- End Codegen

#endif // _USERCONTROLLER_H_