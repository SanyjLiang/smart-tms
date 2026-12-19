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
#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)


// Fleet picker item model, aligned with the C8 contract
class FleetDTO : public oatpp::DTO {
    DTO_INIT(FleetDTO, DTO);

    // Fleet ID
    DTO_FIELD(UInt64, fleetId);
    DTO_FIELD_INFO(fleetId) {
        info->required = true;
        info->description = ZH_WORDS_GETTER("fleet.field.fleet-id");
    }

    // Fleet name
    DTO_FIELD(String, fleetName);
    DTO_FIELD_INFO(fleetName) {
        info->required = true;
        info->description = ZH_WORDS_GETTER("fleet.field.fleet-name");
    }

    // Fleet captain name
    DTO_FIELD(String, captainName);
    DTO_FIELD_INFO(captainName) { info->description = ZH_WORDS_GETTER("fleet.field.captain-name"); }
};

//车队分页
class FleetPageDTO : public PageDTO<FleetDTO::Wrapper> {
    DTO_INIT(FleetPageDTO, PageDTO<FleetDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
