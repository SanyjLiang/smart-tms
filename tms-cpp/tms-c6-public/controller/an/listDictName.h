#pragma once
#ifndef _LISTDICTNAME_H_
#define _LISTDICTNAME_H_
/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/13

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

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "Macros.h"
#include "ServerInfo.h"
#include "../../domain/query/an/listDictNameQUERY.h"
#include "../../domain/vo/an/listDictNameVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("data-selection.tag") // Group tag on Swagger

class DictController : public oatpp::web::server::api::ApiController {
    API_ACCESS_DECLARE(DictController);

public:
    // Document the dictionary name interface, the query params come from the DTO
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.dict-name.summary"),
        queryDictValues, DictNameListJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(ListDictNameQuery);
        info->description = ZH_WORDS_GETTER("data-selection.dict-name.description");
        info->queryParams["keyword"].required = false;
    );

    // Bind the dictionary name interface
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET,
        "/app/common/data-selection/query-dict-name", queryDictValues,
        ListDictNameQuery, execQueryDictValues(query));

private:
    DictNameListJsonVO::Wrapper execQueryDictValues(const ListDictNameQuery::Wrapper& query);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_LISTDICTNAME_H_
