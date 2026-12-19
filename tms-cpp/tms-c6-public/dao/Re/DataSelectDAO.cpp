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
#include "stdafx.h"
#include "DataSelectDAO.h"

namespace
{
class VehicleNameMapper : public Mapper<VehicleNameDTO::Wrapper>
{
public:
	VehicleNameDTO::Wrapper mapper(ResultSet* resultSet) const override
	{
		auto item = VehicleNameDTO::createShared();
		item->vehicleId = resultSet->getInt64("vehicle_id");
		item->vehicleNumber = resultSet->getString("vehicle_number").asStdString();
		return item;
	}
};

class EmployeeNameMapper : public Mapper<EmployeeNameDTO::Wrapper>
{
public:
	EmployeeNameDTO::Wrapper mapper(ResultSet* resultSet) const override
	{
		auto item = EmployeeNameDTO::createShared();
		item->employeeId = resultSet->getInt64("employee_id");
		item->actualName = resultSet->getString("actual_name").asStdString();
		return item;
	}
};

}

uint64_t DataSelectDAO::countVehicles(const VehicleNameQuery::Wrapper& query, int64_t employeeId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, employeeId);
	std::string sql = "SELECT COUNT(*) FROM t_vehicle WHERE enterprise_id = (SELECT enterprise_id FROM t_employee WHERE employee_id = ? AND disabled_flag = 0 AND leave_flag = 0 AND deleted_flag = 0) AND deleted_flag = 0 AND disabled_flag = 0";
	if (query->vehicleNumber && !query->vehicleNumber->empty())
	{
		sql += " AND vehicle_number LIKE ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + query->vehicleNumber.getValue("") + "%");
	}
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<VehicleNameDTO::Wrapper> DataSelectDAO::selectVehicles(const VehicleNameQuery::Wrapper& query, int64_t employeeId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, employeeId);
	std::string sql = "SELECT vehicle_id, vehicle_number FROM t_vehicle WHERE enterprise_id = (SELECT enterprise_id FROM t_employee WHERE employee_id = ? AND disabled_flag = 0 AND leave_flag = 0 AND deleted_flag = 0) AND deleted_flag = 0 AND disabled_flag = 0";
	if (query->vehicleNumber && !query->vehicleNumber->empty())
	{
		sql += " AND vehicle_number LIKE ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + query->vehicleNumber.getValue("") + "%");
	}
	sql += " ORDER BY vehicle_number ASC LIMIT ?, ?";
	SQLPARAMS_PUSH(params, "ull", uint64_t, (query->pageIndex.getValue(1) - 1) * query->pageSize.getValue(10));
	SQLPARAMS_PUSH(params, "ull", uint64_t, query->pageSize.getValue(10));
	return sqlSession->executeQuery<VehicleNameDTO::Wrapper>(sql, VehicleNameMapper(), params);
}

std::list<EmployeeNameDTO::Wrapper> DataSelectDAO::selectEmployees(const EmployeeNameQuery::Wrapper& query, int64_t employeeId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, employeeId);
	std::string sql = "SELECT employee_id, actual_name FROM t_employee WHERE enterprise_id = (SELECT enterprise_id FROM t_employee AS current_employee WHERE current_employee.employee_id = ? AND current_employee.disabled_flag = 0 AND current_employee.leave_flag = 0 AND current_employee.deleted_flag = 0) AND disabled_flag = 0 AND leave_flag = 0 AND deleted_flag = 0";
	if (query->actualName && !query->actualName->empty())
	{
		sql += " AND actual_name LIKE ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + query->actualName.getValue("") + "%");
	}
	sql += " ORDER BY actual_name ASC";
	return sqlSession->executeQuery<EmployeeNameDTO::Wrapper>(sql, EmployeeNameMapper(), params);
}
