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
#ifndef C8_FLEET_NAME_D_T_O_H
#define C8_FLEET_NAME_D_T_O_H

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class FleetNameDTO : public oatpp::DTO {
    DTO_INIT(FleetNameDTO, DTO);

    // Unique fleet ID returned by the picker.
    DTO_FIELD(UInt64, fleetId);
    DTO_FIELD_INFO(fleetId) {
        info->description = ZH_WORDS_GETTER("data-selection.field.fleetId");
        info->required = true;
    }

    // Displayed fleet name.
    DTO_FIELD(String, fleetName);
    DTO_FIELD_INFO(fleetName) {
        info->description = ZH_WORDS_GETTER("data-selection.field.fleetName");
        info->required = true;
    }
    DTO_FIELD(String, captainName);
    DTO_FIELD_INFO(captainName) {
        info->description = ZH_WORDS_GETTER("data-selection.field.captainName");
    }
};

// A page of fleet options.
class FleetNamePageDTO : public PageDTO<FleetNameDTO::Wrapper> {
    DTO_INIT(FleetNamePageDTO, PageDTO<FleetNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // C8_FLEET_NAME_D_T_O_H
