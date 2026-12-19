#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/25 22:50:00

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
#ifndef _DRIVER_NAME_DTO_
#define _DRIVER_NAME_DTO_

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Driver name item returned by paginated driver selection.
 */
class DriverNameDTO : public oatpp::DTO
{
	DTO_INIT(DriverNameDTO, DTO);

	// 司机 ID
	DTO_FIELD(UInt64, driverId);
	DTO_FIELD_INFO(driverId) {
		info->description = ZH_WORDS_GETTER("driver.field.driverId");
	}

	// Driver full name
	DTO_FIELD(String, driverName);
	DTO_FIELD_INFO(driverName) {
		info->description = ZH_WORDS_GETTER("driver.field.driverName");
	}

	// Driver mobile phone number
	DTO_FIELD(String, telephone);
	DTO_FIELD_INFO(telephone) {
		info->description = ZH_WORDS_GETTER("driver.field.telephone");
	}
};

/**
 * Paginated driver name list data object.
 */
class DriverNamePageDTO : public PageDTO<DriverNameDTO::Wrapper>
{
	DTO_INIT(DriverNamePageDTO, PageDTO<DriverNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_NAME_DTO_
