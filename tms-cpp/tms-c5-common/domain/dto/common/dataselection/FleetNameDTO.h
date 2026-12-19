#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanglong
 @Date: 2026/11/21 00:40:00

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
#ifndef _FLEET_NAME_DTO_
#define _FLEET_NAME_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Fleet name data transfer object, only id and name are exposed
 * to the drop-down component.
 */
class FleetNameDTO : public oatpp::DTO
{
	DTO_INIT(FleetNameDTO, DTO);
	// Primary key, mapped from t_fleet.fleet_id by the dao layer
	DTO_FIELD(Int64, fleetId);
	DTO_FIELD_INFO(fleetId) {
		info->description = ZH_WORDS_GETTER("common.field.id");
		info->required = true;
	}
	// Fleet name, mapped from t_fleet.fleet_name by the dao layer
	DTO_FIELD(String, fleetName);
	DTO_FIELD_INFO(fleetName) {
		info->description = ZH_WORDS_GETTER("common.field.name");
		info->required = true;
	}
	// Captain name, mapped from t_fleet.captain_name by the dao layer
	DTO_FIELD(String, captainName);
	DTO_FIELD_INFO(captainName) {
		info->description = ZH_WORDS_GETTER("common.field.name");
		info->required = false;
	}
public:
	// Sample values, they are shown by the Swagger response example
	FleetNameDTO() {
		this->fleetId = Int64(3001);
		this->fleetName = ZH_WORDS_GETTER("common.sample.fleet-1");
	}
};

/**
 * Page data of the fleet name list.
 */
class FleetNamePageDTO : public PageDTO<FleetNameDTO::Wrapper>
{
	DTO_INIT(FleetNamePageDTO, PageDTO<FleetNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_FLEET_NAME_DTO_
