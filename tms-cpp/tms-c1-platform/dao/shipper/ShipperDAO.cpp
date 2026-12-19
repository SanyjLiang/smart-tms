/*
 Copyright Zero One Star. All rights reserved.

 @Author: white1
 @Date: 2026/11/27 22:00:00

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
#include "ShipperDAO.h"
#include "ShipperMapper.h"

#include <string>

// Query one shipper, used by the order detail
PtrShipperDO ShipperDAO::selectById(int64_t shipperId, int64_t enterpriseId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, shipperId);
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

	std::string sql = "SELECT shipper_id,short_name,consignor "
		"FROM t_shipper WHERE shipper_id = ? AND enterprise_id = ? AND deleted_flag = 0";
	return sqlSession->executeQueryOne<PtrShipperDO>(sql, ShipperMapper(), params);
}

// Query a batch of shippers, used by the order list
std::list<PtrShipperDO> ShipperDAO::selectByIds(const std::vector<int64_t>& shipperIds, int64_t enterpriseId)
{
	if (shipperIds.empty()) {
		return {};
	}

	SqlParams params;
	std::string sql = "SELECT shipper_id,short_name,consignor FROM t_shipper WHERE shipper_id IN (";
	for (size_t i = 0; i < shipperIds.size(); i++) {
		if (i > 0) sql += ",";
		sql += "?";
	}
	sql += ") AND enterprise_id = ? AND deleted_flag = 0";

	// The placeholders of the IN clause come first, the enterprise id comes last
	for (const auto& one : shipperIds) {
		SQLPARAMS_PUSH(params, "ll", int64_t, one);
	}
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

	return sqlSession->executeQuery<PtrShipperDO>(sql, ShipperMapper(), params);
}
