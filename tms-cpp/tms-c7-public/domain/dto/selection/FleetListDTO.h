#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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
#ifndef _FLEET_DTO_
#define _FLEET_DTO_

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class FleetDTO : public oatpp::DTO
{
	DTO_INIT(FleetDTO, DTO);
	API_DTO_FIELD_DEFAULT(UInt64, fleetId, ZH_WORDS_GETTER("fleet.field.fleetId"));
	API_DTO_FIELD_DEFAULT(String, fleetName, ZH_WORDS_GETTER("fleet.field.fleetName"));
	API_DTO_FIELD_DEFAULT(String, captainName, ZH_WORDS_GETTER("fleet.field.captainName"));
};

class FleetPageDTO : public PageDTO<FleetDTO::Wrapper>
{
	DTO_INIT(FleetPageDTO, PageDTO<FleetDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_FLEET_DTO_
