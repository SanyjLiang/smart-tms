#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: t
 @Date: 2026/11/25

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

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Driver name data transfer object, only the primary key, the name and
 * the phone are exposed to the drop-down component of the mobile pages.
 *
 * The phone is part of the item because the driver picker searches the
 * driver by the name or by the phone and it shows both of them.
 */
class DriverNameDTO : public oatpp::DTO
{
	DTO_INIT(DriverNameDTO, DTO);
	// Primary key, mapped from t_driver.driver_id by the dao layer
	DTO_FIELD(Int64, driverId);
	DTO_FIELD_INFO(driverId) {
		info->description = ZH_WORDS_GETTER("common.field.id");
		info->required = true;
	}
	// Driver name, mapped from t_driver.driver_name by the dao layer
	DTO_FIELD(String, driverName);
	DTO_FIELD_INFO(driverName) {
		info->description = ZH_WORDS_GETTER("common.field.name");
		info->required = true;
	}
	// Driver phone, mapped from t_driver.telephone by the dao layer
	DTO_FIELD(String, telephone);
	DTO_FIELD_INFO(telephone) {
		info->description = ZH_WORDS_GETTER("common.field.phone");
		info->required = false;
	}
public:
	// Sample values, they are shown by the Swagger response example
	DriverNameDTO() {
		this->driverId = Int64(5001);
		this->driverName = ZH_WORDS_GETTER("common.sample.driver-1");
		this->telephone = "13600000001";
	}
};

/**
 * Page data of the driver name list.
 */
class DriverNamePageDTO : public PageDTO<DriverNameDTO::Wrapper>
{
	DTO_INIT(DriverNamePageDTO, PageDTO<DriverNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_NAME_DTO_
