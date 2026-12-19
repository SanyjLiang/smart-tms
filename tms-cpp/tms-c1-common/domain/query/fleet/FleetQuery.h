#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zero-one
 @Date: 2025/11/20 11:20:00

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
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"
#include <domain/query/PageQuery.h>
#include "Macros.h"
#include "ServerInfo.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Fleet picker query model, aligned with the C8 contract
class FleetQuery : public PageQuery {
    DTO_INIT(FleetQuery, PageQuery);

    // Keyword matched against the fleet name or the captain name
    DTO_FIELD(String, fleetName);
    DTO_FIELD_INFO(fleetName) {
        info->required = false;
        info->description = ZH_WORDS_GETTER("fleet.field.fleet-keyword");
    }
};

#include OATPP_CODEGEN_END(DTO)
