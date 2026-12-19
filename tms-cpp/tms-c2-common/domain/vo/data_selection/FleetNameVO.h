#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: C8 interface contract draft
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
#ifndef C8_FLEET_NAME_V_O_H
#define C8_FLEET_NAME_V_O_H


#include "../../dto/data_selection/FleetNameDTO.h"
#include "domain/vo/JsonVO.h"
#include OATPP_CODEGEN_BEGIN(DTO)
class FleetNamePageJsonVO : public JsonVO<FleetNamePageDTO::Wrapper> {
    DTO_INIT(FleetNamePageJsonVO, JsonVO<FleetNamePageDTO::Wrapper>);
public:
    FleetNamePageJsonVO() {
        data = FleetNamePageDTO::createShared();
        data->pageSize = 10;
        data->rows = oatpp::List<FleetNameDTO::Wrapper>::createShared();
    }
};
#include OATPP_CODEGEN_END(DTO)

#endif // C8_FLEET_NAME_V_O_H
