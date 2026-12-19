/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/13 10:00:00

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
#include "WaybillLoadUnloadDAO.h"
#include "dao/hermir/ReadQuery.h"
#include "id/SnowFlake.h"
#include <cstdint>

namespace
{
std::string readString(sql::ResultSet* result, const std::string& column)
{
	return result->isNull(column) ? std::string() : std::string(result->getString(column).c_str());
}

void fillVoucherRow(sql::ResultSet* result, WaybillVoucherRow& row)
{
	row.voucherId = result->getUInt64("waybill_voucher_id");
	row.waybillId = result->getUInt64("waybill_id");
	row.type = result->getInt("type");
	row.attachment = readString(result, "attachment");
	row.sceneAttachment = readString(result, "scene_attachment");
	row.poundListAttachment = readString(result, "pound_list_attachment");
	row.location = readString(result, "location");
	row.longitude = readString(result, "longitude");
	row.latitude = readString(result, "latitude");
	row.createTime = readString(result, "create_time");
	row.createUserId = result->getUInt64("create_user_id");
	row.createUserName = readString(result, "create_user_name");
	row.createUserType = result->getInt("create_user_type");
	row.createUserTypeDesc = readString(result, "create_user_type_desc");
}
}

bool WaybillLoadUnloadDAO::selectWaybillDetail(uint64_t waybillId, WaybillDetailRow& row)
{
	const std::string sql =
		"SELECT w.waybill_id, w.waybill_number, w.waybill_status, w.route_name, w.lead_seal_number, "
		"d.driver_name, v.vehicle_number "
		"FROM t_waybill w "
		"LEFT JOIN t_driver d ON d.driver_id = w.driver_id "
		"LEFT JOIN t_vehicle v ON v.vehicle_id = w.vehicle_id "
		"WHERE w.waybill_id = ?";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	hermir::ReadQuery query(sqlSession, sql, params);
	auto* result = query.get();
	row = WaybillDetailRow();
	if (!result->next())
		return true;
	row.found = true;
	row.waybillId = result->getUInt64("waybill_id");
	row.waybillNumber = readString(result, "waybill_number");
	row.waybillStatus = result->getInt("waybill_status");
	row.routeName = readString(result, "route_name");
	row.leadSealNumber = readString(result, "lead_seal_number");
	row.driverName = readString(result, "driver_name");
	row.vehicleNumber = readString(result, "vehicle_number");
	return true;
}

bool WaybillLoadUnloadDAO::selectWaybillStatus(uint64_t waybillId, int& waybillStatus, std::string& leadSealNumber)
{
	const std::string sql = "SELECT waybill_status, lead_seal_number FROM t_waybill WHERE waybill_id = ?";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	hermir::ReadQuery query(sqlSession, sql, params);
	auto* result = query.get();
	if (!result->next())
		return false;
	waybillStatus = result->getInt("waybill_status");
	leadSealNumber = readString(result, "lead_seal_number");
	return true;
}

std::list<WaybillVoucherRow> WaybillLoadUnloadDAO::selectVoucherList(uint64_t waybillId, bool filterType, int32_t type)
{
	std::string sql =
		"SELECT waybill_voucher_id, waybill_id, type, attachment, scene_attachment, pound_list_attachment, "
		"location, longitude, latitude, create_time, create_user_id, create_user_name, create_user_type, create_user_type_desc "
		"FROM t_waybill_voucher WHERE waybill_id = ?";
	if (filterType)
		sql += " AND type = ?";
	sql += " ORDER BY create_time ASC, waybill_voucher_id ASC";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	if (filterType)
		SQLPARAMS_PUSH(params, "i", int, type);
	hermir::ReadQuery query(sqlSession, sql, params);
	auto* result = query.get();
	std::list<WaybillVoucherRow> rows;
	while (result->next())
	{
		WaybillVoucherRow row;
		fillVoucherRow(result, row);
		rows.push_back(row);
	}
	return rows;
}

bool WaybillLoadUnloadDAO::selectVoucher(uint64_t voucherId, WaybillVoucherRow& row)
{
	const std::string sql =
		"SELECT waybill_voucher_id, waybill_id, type, attachment, scene_attachment, pound_list_attachment, "
		"location, longitude, latitude, create_time, create_user_id, create_user_name, create_user_type, create_user_type_desc "
		"FROM t_waybill_voucher WHERE waybill_voucher_id = ?";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, voucherId);
	hermir::ReadQuery query(sqlSession, sql, params);
	auto* result = query.get();
	row = WaybillVoucherRow();
	if (!result->next())
		return true;
	fillVoucherRow(result, row);
	return true;
}

int64_t WaybillLoadUnloadDAO::countVoucherByType(uint64_t waybillId, int type)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	SQLPARAMS_PUSH(params, "i", int, type);
	return sqlSession->executeQueryNumerical("SELECT COUNT(*) FROM t_waybill_voucher WHERE waybill_id = ? AND type = ?", params);
}

bool WaybillLoadUnloadDAO::insertVoucher(WaybillVoucherRow& row)
{
	const std::string sql =
		"INSERT INTO t_waybill_voucher (waybill_voucher_id, waybill_id, type, attachment, scene_attachment, "
		"pound_list_attachment, location, longitude, latitude, create_user_id, create_user_name, "
		"create_user_type, create_user_type_desc, create_time) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, row.voucherId);
	SQLPARAMS_PUSH(params, "ull", uint64_t, row.waybillId);
	SQLPARAMS_PUSH(params, "i", int, row.type);
	if (row.attachment.empty()) SQLPARAMS_PUSH(params, "nul", int, 1); else SQLPARAMS_PUSH(params, "s", std::string, row.attachment);
	if (row.sceneAttachment.empty()) SQLPARAMS_PUSH(params, "nul", int, 1); else SQLPARAMS_PUSH(params, "s", std::string, row.sceneAttachment);
	if (row.poundListAttachment.empty()) SQLPARAMS_PUSH(params, "nul", int, 1); else SQLPARAMS_PUSH(params, "s", std::string, row.poundListAttachment);
	if (row.location.empty()) SQLPARAMS_PUSH(params, "nul", int, 1); else SQLPARAMS_PUSH(params, "s", std::string, row.location);
	if (row.longitude.empty()) SQLPARAMS_PUSH(params, "nul", int, 1); else SQLPARAMS_PUSH(params, "s", std::string, row.longitude);
	if (row.latitude.empty()) SQLPARAMS_PUSH(params, "nul", int, 1); else SQLPARAMS_PUSH(params, "s", std::string, row.latitude);
	SQLPARAMS_PUSH(params, "ull", uint64_t, row.createUserId);
	SQLPARAMS_PUSH(params, "s", std::string, row.createUserName);
	SQLPARAMS_PUSH(params, "i", int, row.createUserType);
	SQLPARAMS_PUSH(params, "s", std::string, row.createUserTypeDesc);
	SQLPARAMS_PUSH(params, "dt", std::string, row.createTime);
	return sqlSession->executeUpdate(sql, params) == 1;
}

int WaybillLoadUnloadDAO::updateVoucher(const WaybillVoucherRow& row)
{
	const std::string sql =
		"UPDATE t_waybill_voucher SET attachment = ?, scene_attachment = ?, pound_list_attachment = ?, "
		"location = ?, longitude = ?, latitude = ?, create_time = ? WHERE waybill_voucher_id = ?";
	SqlParams params;
	if (row.attachment.empty()) SQLPARAMS_PUSH(params, "nul", int, 1); else SQLPARAMS_PUSH(params, "s", std::string, row.attachment);
	if (row.sceneAttachment.empty()) SQLPARAMS_PUSH(params, "nul", int, 1); else SQLPARAMS_PUSH(params, "s", std::string, row.sceneAttachment);
	if (row.poundListAttachment.empty()) SQLPARAMS_PUSH(params, "nul", int, 1); else SQLPARAMS_PUSH(params, "s", std::string, row.poundListAttachment);
	if (row.location.empty()) SQLPARAMS_PUSH(params, "nul", int, 1); else SQLPARAMS_PUSH(params, "s", std::string, row.location);
	if (row.longitude.empty()) SQLPARAMS_PUSH(params, "nul", int, 1); else SQLPARAMS_PUSH(params, "s", std::string, row.longitude);
	if (row.latitude.empty()) SQLPARAMS_PUSH(params, "nul", int, 1); else SQLPARAMS_PUSH(params, "s", std::string, row.latitude);
	SQLPARAMS_PUSH(params, "dt", std::string, row.createTime);
	SQLPARAMS_PUSH(params, "ull", uint64_t, row.voucherId);
	return sqlSession->executeUpdate(sql, params);
}

int WaybillLoadUnloadDAO::updateLeadSealNumber(uint64_t waybillId, const std::string& leadSealNumber, const std::string& updateTime)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, leadSealNumber);
	SQLPARAMS_PUSH(params, "dt", std::string, updateTime);
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	return sqlSession->executeUpdate("UPDATE t_waybill SET lead_seal_number = ?, update_time = ? WHERE waybill_id = ?", params);
}

uint64_t WaybillLoadUnloadDAO::nextVoucherId()
{
	return SnowFlake::getInstance()->nextId() & 0x7FFFFFFFFFFFFFFFULL;
}
