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
#include "stdafx.h"
#include <sstream>
#include "VehicleDAO.h"
#include "VehicleMapper.h"
#include "../../domain/do/wan/BracketDO.h"

// Explicit column list of t_vehicle: never use SELECT * (index cover + less IO).
static const char* VEHICLE_COLUMNS =
	"vehicle_id, enterprise_id, business_mode, shorthand, vehicle_number,"
	" province, province_name, city, city_name, district, district_name,"
	" vehicle_plate_color_code, vehicle_type, gross_mass, vehicle_tonnage,"
	" curb_weight, traction_weight, gabarite, owner, owner_type, vin, license_no,"
	" nature, engine_number, vehicle_registration_certificate_no,"
	" vehicle_energy_type, bracket_id, driving_license_attachment,"
	" issuing_organizations, register_date, issue_date, expire_date,"
	" driving_license_ectype_attachment, road_transport_certificate_number,"
	" road_transport_certificate_attachment,"
	" road_transport_business_license_number,"
	" road_transport_certificate_expire_date,"
	" road_transport_certificate_start_date, vehicle_audit_expire_date,"
	" rely_enterprise_name, rely_enterprise_attachment,"
	" rely_enterprise_expire_date,"
	" rely_enterprise_business_license_attachment,"
	" rely_enterprise_unified_social_credit_code,"
	" rely_enterprise_road_transport_business_license_number,"
	" rely_enterprise_road_transport_business_license_attachment,"
	" rely_enterprise_road_transport_business_license_issue_date,"
	" rely_enterprise_road_transport_business_license_expire_date,"
	" manager_id, model, receive_user_name, receive_bank_name, receive_bank_no,"
	" remark, audit_remark, audit_status, disabled_flag, deleted_flag,"
	" create_user_id, create_user_name, create_user_type, create_user_type_desc,"
	" update_user_id, update_user_name, update_time, create_time";

namespace
{
	/**
	 * Row mapper of the trailer record. Only the two columns this module reads
	 * (bracket_id, bracket_no) are filled, every other member of BracketDO keeps
	 * its default value and must not be read through its getter.
	 */
	class BracketPlateMapper : public Mapper<PtrBracketDO>
	{
	public:
		PtrBracketDO mapper(ResultSet* resultSet) const override
		{
			auto data = std::make_shared<BracketDO>();
			data->setBracketId(resultSet->isNull("bracket_id") ? 0 : resultSet->getInt64("bracket_id"));
			data->setBracketNo(resultSet->isNull("bracket_no") ? std::string() : std::string(resultSet->getString("bracket_no")));
			return data;
		}
	};

	// Split a comma separated integer list such as "1, 2,3".
	// Returns false as soon as one token is not a plain integer.
	bool parseIntList(const std::string& text, std::list<int>& values)
	{
		values.clear();
		std::stringstream stream(text);
		std::string token;
		while (std::getline(stream, token, ','))
		{
			size_t begin = token.find_first_not_of(" \t");
			if (begin == std::string::npos)
			{
				continue;
			}
			size_t end = token.find_last_not_of(" \t");
			std::string trimmed = token.substr(begin, end - begin + 1);
			size_t index = 0;
			try
			{
				int value = std::stoi(trimmed, &index);
				if (index != trimmed.size())
				{
					return false;
				}
				values.push_back(value);
			}
			catch (const std::exception&)
			{
				return false;
			}
		}
		return true;
	}
}

std::string VehicleDAO::queryConditionBuilder(const GetVehicleListQuery::Wrapper& query, SqlParams& params, uint64_t enterpriseId)
{
	// Soft-deleted vehicles are never visible on the list page.
	// The enterprise filter comes first so its placeholder is bound before any
	// optional condition below pushes its own parameter.
	std::ostringstream sqlCondition;
	sqlCondition << " WHERE v.deleted_flag = 0 AND v.enterprise_id = ?";
	SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);

	// keyword: match plate number, owner or a related driver name
	if (query->keyword && !query->keyword->empty())
	{
		sqlCondition << " AND (v.vehicle_number LIKE CONCAT('%', ?, '%')"
			<< " OR v.owner LIKE CONCAT('%', ?, '%')"
			<< " OR EXISTS (SELECT 1 FROM t_driver_vehicle dv"
			<< " INNER JOIN t_driver d ON d.driver_id = dv.driver_id"
			<< " WHERE dv.vehicle_id = v.vehicle_id"
			<< " AND d.deleted_flag = 0"
			<< " AND d.driver_name LIKE CONCAT('%', ?, '%')))";
		std::string keyword = query->keyword.getValue("");
		SQLPARAMS_PUSH(params, "s", std::string, keyword);
		SQLPARAMS_PUSH(params, "s", std::string, keyword);
		SQLPARAMS_PUSH(params, "s", std::string, keyword);
	}

	// plate number filter (substring match)
	if (query->vehicle_number && !query->vehicle_number->empty())
	{
		sqlCondition << " AND v.vehicle_number LIKE CONCAT('%', ?, '%')";
		SQLPARAMS_PUSH(params, "s", std::string, query->vehicle_number.getValue(""));
	}

	// business mode multi-select, comma separated: "1,2,3"
	if (query->business_mode && !query->business_mode->empty())
	{
		std::list<int> modes;
		// An unparsable value is ignored: the controller rejects it before this point.
		if (parseIntList(query->business_mode.getValue(""), modes) && !modes.empty())
		{
			std::ostringstream placeholders;
			int bindCount = 0;
			for (auto value : modes)
			{
				placeholders << (bindCount++ == 0 ? "?" : ",?");
				SQLPARAMS_PUSH(params, "i", int, value);
			}
			sqlCondition << " AND v.business_mode IN (" << placeholders.str() << ")";
		}
	}

	// audit status multi-select, comma separated: "1,2,3"
	if (query->audit_status && !query->audit_status->empty())
	{
		std::list<int> statuses;
		if (parseIntList(query->audit_status.getValue(""), statuses) && !statuses.empty())
		{
			std::ostringstream placeholders;
			int bindCount = 0;
			for (auto value : statuses)
			{
				placeholders << (bindCount++ == 0 ? "?" : ",?");
				SQLPARAMS_PUSH(params, "i", int, value);
			}
			sqlCondition << " AND v.audit_status IN (" << placeholders.str() << ")";
		}
	}

	// create date (yyyy-MM-dd): half-open range keeps the create_time index usable
	if (query->create_date && !query->create_date->empty())
	{
		sqlCondition << " AND v.create_time >= ? AND v.create_time < DATE_ADD(?, INTERVAL 1 DAY)";
		std::string date = query->create_date.getValue("");
		SQLPARAMS_PUSH(params, "s", std::string, date);
		SQLPARAMS_PUSH(params, "s", std::string, date);
	}

	return sqlCondition.str();
}

uint64_t VehicleDAO::count(const GetVehicleListQuery::Wrapper& query, uint64_t enterpriseId)
{
	SqlParams params;
	std::string sql = "SELECT COUNT(*) FROM t_vehicle v ";
	// Append the query conditions.
	sql += queryConditionBuilder(query, params, enterpriseId);
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<VehicleViewDO> VehicleDAO::selectWithPage(const GetVehicleListQuery::Wrapper& query, uint64_t enterpriseId)
{
	SqlParams params;
	// Only the list columns are fetched, and the trailer plate is joined by PK.
	// bracket_id points at t_bracket, not at t_vehicle.
	std::string sql =
		"SELECT v.vehicle_id, v.vehicle_number, b.bracket_no AS trailer_plate_no,"
		" v.vehicle_type, v.owner, v.business_mode, v.audit_status"
		" FROM t_vehicle v"
		" LEFT JOIN t_bracket b ON b.bracket_id = v.bracket_id AND b.deleted_flag = 0";
	// Append the query conditions.
	sql += queryConditionBuilder(query, params, enterpriseId);
	// Stable order: newest first, primary key breaks ties.
	sql += " ORDER BY v.create_time DESC, v.vehicle_id DESC LIMIT ?, ?";

	uint64_t pageIndex = query->pageIndex.getValue(1);
	uint64_t pageSize = query->pageSize.getValue(10);
	if (pageIndex < 1) pageIndex = 1;
	if (pageSize < 1) pageSize = 10;
	uint64_t offset = (pageIndex - 1) * pageSize;
	SQLPARAMS_PUSH(params, "ull", uint64_t, offset);
	SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);

	return sqlSession->executeQuery<VehicleViewDO>(sql, VehicleViewMapper(), params);
}

PtrVehicleDO VehicleDAO::selectById(std::int64_t vehicleId, uint64_t enterpriseId)
{
	// Explicit column list instead of SELECT *.
	std::string sql = "SELECT ";
	sql += VEHICLE_COLUMNS;
	sql += " FROM t_vehicle WHERE vehicle_id = ? AND enterprise_id = ? AND deleted_flag = 0";
	return sqlSession->executeQueryOne<PtrVehicleDO>(sql, PtrVehicleMapper(), "%ll%ull", vehicleId, enterpriseId);
}

std::string VehicleDAO::selectTrailerPlateNo(std::int64_t bracketId)
{
	// The trailer lives in t_bracket, its plate number is bracket_no.
	std::string sql = "SELECT bracket_id, bracket_no FROM t_bracket WHERE bracket_id = ? AND deleted_flag = 0";
	PtrBracketDO trailer = sqlSession->executeQueryOne<PtrBracketDO>(sql, BracketPlateMapper(), "%ll", bracketId);
	return trailer ? trailer->getBracketNo() : std::string();
}

std::string VehicleDAO::selectManagerName(std::int64_t managerId)
{
	std::string sql = "SELECT actual_name FROM t_employee WHERE employee_id = ? AND deleted_flag = 0";
	return sqlSession->executeQueryOne<std::string>(sql, SingleStringMapper(), "%ll", managerId);
}

std::map<std::int64_t, std::list<std::string>> VehicleDAO::selectDrivers(const std::list<std::int64_t>& vehicleIds)
{
	std::map<std::int64_t, std::list<std::string>> result;
	if (vehicleIds.empty()) return result;

	// One batch query for the whole page: WHERE vehicle_id IN (...) on the relation table.
	SqlParams params;
	std::ostringstream placeholders;
	bool first = true;
	for (auto vehicleId : vehicleIds)
	{
		placeholders << (first ? "?" : ",?");
		first = false;
		SQLPARAMS_PUSH(params, "ll", std::int64_t, vehicleId);
	}
	std::string sql =
		"SELECT dv.vehicle_id, d.driver_name"
		" FROM t_driver_vehicle dv"
		" INNER JOIN t_driver d ON d.driver_id = dv.driver_id"
		" WHERE dv.vehicle_id IN (" + placeholders.str() + ")"
		" AND d.deleted_flag = 0"
		" ORDER BY dv.vehicle_id, dv.driver_vehicle_id";

	std::list<VehicleDriverRow> rows = sqlSession->executeQuery<VehicleDriverRow>(sql, VehicleDriverMapper(), params);
	for (auto& row : rows)
	{
		result[row.vehicleId].push_back(row.driverName);
	}
	return result;
}
