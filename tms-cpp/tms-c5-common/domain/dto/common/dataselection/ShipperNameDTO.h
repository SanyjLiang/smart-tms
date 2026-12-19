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
#ifndef _SHIPPER_NAME_DTO_
#define _SHIPPER_NAME_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Shipper name data transfer object, only the primary key and the
 * name are exposed to the drop-down component of the mobile pages.
 *
 * The name column of t_shipper is consignor, it is not shipper_name,
 * the dao layer maps it to the name field below.
 */
class ShipperNameDTO : public oatpp::DTO
{
	DTO_INIT(ShipperNameDTO, DTO);
	// Primary key, mapped from t_shipper.shipper_id by the dao layer
	DTO_FIELD(Int64, shipperId);
	DTO_FIELD_INFO(shipperId) {
		info->description = ZH_WORDS_GETTER("common.field.id");
		info->required = true;
	}
	// Shipper name, mapped from t_shipper.consignor by the dao layer
	DTO_FIELD(String, consignor);
	DTO_FIELD_INFO(consignor) {
		info->description = ZH_WORDS_GETTER("common.field.name");
		info->required = true;
	}
public:
	// Sample values, they are shown by the Swagger response example
	ShipperNameDTO() {
		this->shipperId = Int64(4001);
		this->consignor = ZH_WORDS_GETTER("common.sample.shipper-1");
	}
};

/**
 * Page data of the shipper name list.
 */
class ShipperNamePageDTO : public PageDTO<ShipperNameDTO::Wrapper>
{
	DTO_INIT(ShipperNamePageDTO, PageDTO<ShipperNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_SHIPPER_NAME_DTO_
