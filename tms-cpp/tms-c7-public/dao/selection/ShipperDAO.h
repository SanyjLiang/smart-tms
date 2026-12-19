#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/29 22:05:00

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
#ifndef _SHIPPER_DAO_
#define _SHIPPER_DAO_

#include "BaseDAO.h"
#include "domain/do/selection/ShipperDO.h"
#include <cstdint>
#include <list>
#include <string>

/**
 * Data access object for paginated shipper name selection on table t_shipper.
 */
class ShipperDAO : public BaseDAO
{
private:
	// Build shared WHERE clause and bind parameters for count and page queries.
	std::string buildNameListCondition(
		std::uint64_t enterpriseId, const std::string& keyword, SqlParams& params) const;

public:
	// Count enabled and non-deleted shippers matching the enterprise and optional keyword.
	std::uint64_t countNameList(std::uint64_t enterpriseId, const std::string& keyword);

	// Query paginated shipper ID, full name, and short name ordered by shipper_id.
	// Populated DO fields: shipperId, consignor, shortName.
	std::list<PtrShipperDO> selectNameListWithPage(
		std::uint64_t enterpriseId, const std::string& keyword,
		std::uint64_t pageIndex, std::uint64_t pageSize);
};

#endif // !_SHIPPER_DAO_
