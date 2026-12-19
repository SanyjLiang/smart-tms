#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: dev
 @Date: 2026/11/23 14:20:00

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
#ifndef _DELETE_VEHICLE_DTO_
#define _DELETE_VEHICLE_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of the delete vehicle endpoint.
 */
class DeleteVehicleDTO : public oatpp::DTO
{
	DTO_INIT(DeleteVehicleDTO, DTO);
	// vehicle ids, batch delete is supported
	API_DTO_FIELD_REQUIRE(List<String>, ids, ZH_WORDS_GETTER("delete_vehicle.field.ids"), true);
public:
	// Validate the request data
	std::string validate()
	{
		if (!ids || ids->empty())
			return "ids invalidate.";
		for (auto one : *ids.get())
		{
			if (!one || one->empty())
				return "ids invalidate.";
		}
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DELETE_VEHICLE_DTO_
