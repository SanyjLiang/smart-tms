#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: C8
 @Date: 2026/11/21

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
#ifndef C8_FLEET_NAME_QUERY_H
#define C8_FLEET_NAME_QUERY_H


#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include OATPP_CODEGEN_BEGIN(DTO)

class FleetNameQuery : public PageQuery {
    DTO_INIT(FleetNameQuery, PageQuery);
    // Keyword matched against the fleet name or captain name.
    DTO_FIELD(String, fleetName) = "";
    DTO_FIELD_INFO(fleetName) {
        info->description = ZH_WORDS_GETTER("data-selection.field.fleetKeyword");
        info->required = false;
    }
};
#include OATPP_CODEGEN_END(DTO)
#endif // C8_FLEET_NAME_QUERY_H
