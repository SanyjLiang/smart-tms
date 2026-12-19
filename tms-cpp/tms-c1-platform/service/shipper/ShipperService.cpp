/*
 Copyright Zero One Star. All rights reserved.

 @Author: white1
 @Date: 2026/11/28 20:20:00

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
#include "stdafx.h"
#include "ShipperService.h"
#include "dao/shipper/ShipperDAO.h"

#include <cstdint>
#include <map>
#include <string>
#include <vector>

// Get the short names of the given shippers, the key is the shipper id
std::map<int64_t, std::string> ShipperService::getShortNames(const std::vector<int64_t>& shipperIds, int64_t enterpriseId)
{
	std::map<int64_t, std::string> result;
	if (shipperIds.empty()) {
		return result;
	}

	ShipperDAO dao;
	for (const auto& one : dao.selectByIds(shipperIds, enterpriseId)) {
		if (!one) {
			continue;
		}
		result[one->getShipperId()] = one->getShortName();
	}
	return result;
}
