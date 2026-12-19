#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 12:30:00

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
#ifndef _DRIVER_VO_H_
#define _DRIVER_VO_H_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * One driver item of the driver selector: ID and name.
 */
class DriverVO : public oatpp::DTO
{
	DTO_INIT(DriverVO, DTO);

	// Driver ID
	API_DTO_FIELD_REQUIRE(UInt64, driverId, ZH_WORDS_GETTER("data-selection.field.driverId"), true);
	// Driver name
	API_DTO_FIELD_REQUIRE(String, driverName, ZH_WORDS_GETTER("data-selection.field.driverName"), true);
	// Driver telephone
	API_DTO_FIELD_REQUIRE(String, telephone, ZH_WORDS_GETTER("data-selection.field.telephone"), true);

public:
	DriverVO()
	{
		driverId = 2001;
		driverName = "John Smith";
		telephone = "13800000001";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_VO_H_
