#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/29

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
#include "BaseDAO.h"
#include "domain/query/Re/DataSelectQuery.h"
#include "domain/dto/Re/DataSelectDTO.h"

class DataSelectDAO : public BaseDAO
{
public:
	uint64_t countVehicles(const VehicleNameQuery::Wrapper& query, int64_t employeeId);
	std::list<VehicleNameDTO::Wrapper> selectVehicles(const VehicleNameQuery::Wrapper& query, int64_t employeeId);
	std::list<EmployeeNameDTO::Wrapper> selectEmployees(const EmployeeNameQuery::Wrapper& query, int64_t employeeId);
};
