#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 13:40:00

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
#ifndef _DATA_SELECTION_QUERIES_H_
#define _DATA_SELECTION_QUERIES_H_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Child area query, the result is not paged.
 */
class AreaQuery : public oatpp::DTO
{
	DTO_INIT(AreaQuery, DTO);

	// Parent area code, 0 selects the top level areas
	API_DTO_FIELD(String, parentCode, ZH_WORDS_GETTER("data-selection.field.parentCode"), false, "0");
	// Area name, matched by containment
	API_DTO_FIELD(String, areaName, ZH_WORDS_GETTER("data-selection.field.areaName"), false, "");
};

/**
 * Shipper name query, inherits pageIndex and pageSize from PageQuery.
 */
class ShipperQuery : public PageQuery
{
	DTO_INIT(ShipperQuery, PageQuery);

	// Shipper name, matched by containment
	API_DTO_FIELD_REQUIRE(String, consignor, ZH_WORDS_GETTER("data-selection.field.consignor"), false);
};

/**
 * Driver name query, inherits pageIndex and pageSize from PageQuery.
 */
class DriverQuery : public PageQuery
{
	DTO_INIT(DriverQuery, PageQuery);

	// Driver name, matched by containment
	API_DTO_FIELD_REQUIRE(String, driverName, ZH_WORDS_GETTER("data-selection.field.driverName"), false);
	// Driver telephone, matched by containment
	API_DTO_FIELD_REQUIRE(String, telephone, ZH_WORDS_GETTER("data-selection.field.telephone"), false);
};

/**
 * Vehicle name query, inherits pageIndex and pageSize from PageQuery.
 */
class VehicleQuery : public PageQuery
{
	DTO_INIT(VehicleQuery, PageQuery);

	// Vehicle number, matched by containment
	API_DTO_FIELD_REQUIRE(String, vehicleNumber, ZH_WORDS_GETTER("data-selection.field.vehicleNumber"), false);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DATA_SELECTION_QUERIES_H_
