#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhufu
 @Date: 2026/12/02 10:00:00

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
#ifndef _VEHICLE_DAO_
#define _VEHICLE_DAO_
#include <cstdint>
#include <list>
#include <map>
#include <string>
#include "BaseDAO.h"
#include "../../domain/do/yirihuaqi/VehicleDO.h"
#include "../../domain/do/zhufu/VehicleViewDO.h"
#include "../../domain/query/zhufu/GetVehicleListQuery.h"

/**
 * Database access object for t_vehicle.
 */
class VehicleDAO : public BaseDAO
{
private:
	/**
	 * Build the shared WHERE clause for count / page queries.
	 * Every fragment is appended with a matching bind parameter, so the
	 * order of the SQL placeholders and SqlParams stays identical.
	 * @param query list query object
	 * @param params bind parameter collector
	 * @param enterpriseId enterprise of the caller, always bound first
	 * @return the WHERE clause (always starts with the soft-delete filter)
	 */
	inline std::string queryConditionBuilder(const GetVehicleListQuery::Wrapper& query, SqlParams& params, uint64_t enterpriseId);
public:
	// Count the vehicles matching the query inside one enterprise.
	uint64_t count(const GetVehicleListQuery::Wrapper& query, uint64_t enterpriseId);
	// Query one page of list rows (already joined with the trailer plate).
	std::list<VehicleViewDO> selectWithPage(const GetVehicleListQuery::Wrapper& query, uint64_t enterpriseId);
	// Query one full vehicle record by primary key inside one enterprise.
	PtrVehicleDO selectById(std::int64_t vehicleId, uint64_t enterpriseId);
	// Query the plate number of the trailer referenced by bracket_id.
	std::string selectTrailerPlateNo(std::int64_t bracketId);
	// Query the real name of the manager from t_employee.
	std::string selectManagerName(std::int64_t managerId);
	// Batch query driver names of the given vehicles (one query per page, no N+1).
	std::map<std::int64_t, std::list<std::string>> selectDrivers(const std::list<std::int64_t>& vehicleIds);
};
#endif // !_VEHICLE_DAO_
