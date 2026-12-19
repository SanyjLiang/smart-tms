/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:40:00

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
#include "WaybillVoucherDAO.h"
#include "WaybillVoucherMapper.h"

#include <string>

namespace
{
	constexpr const char* VOUCHERS =
		"SELECT v.waybill_voucher_id, v.waybill_id, v.type, v.attachment, v.scene_attachment, "
		"v.pound_list_attachment, v.location, v.longitude, v.latitude, v.create_time, "
		"CASE v.type WHEN 1 THEN w.load_pound_list_quantity WHEN 2 THEN w.unload_pound_list_quantity END AS pound_weight "
		"FROM t_waybill_voucher v JOIN t_waybill w ON w.waybill_id = v.waybill_id "
		"WHERE w.enterprise_id = ? ";
}

std::list<PtrWaybillVoucherDO> WaybillVoucherDAO::selectByWaybillId(
	uint64_t waybillId, int64_t enterpriseId, bool filterType, int32_t type)
{
	std::string sql = std::string(VOUCHERS) + "AND v.waybill_id = ?";
	if (filterType)
	{
		sql += " AND v.type = ?";
	}
	sql += " ORDER BY v.create_time DESC, v.waybill_voucher_id DESC";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	if (filterType)
	{
		SQLPARAMS_PUSH(params, "i", int32_t, type);
	}
	return sqlSession->executeQuery<PtrWaybillVoucherDO>(
		sql, WaybillVoucherMapper(), params);
}

PtrWaybillVoucherDO WaybillVoucherDAO::selectById(uint64_t waybillVoucherId, int64_t enterpriseId)
{
	const std::string sql = std::string(VOUCHERS) + "AND v.waybill_voucher_id = ? LIMIT 1";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillVoucherId);
	return sqlSession->executeQueryOne<PtrWaybillVoucherDO>(
		sql, WaybillVoucherMapper(), params);
}

void WaybillVoucherDAO::lockOpenWaybill(uint64_t waybillId, int64_t enterpriseId)
{
	std::unique_ptr<sql::PreparedStatement> stmt(sqlSession->getConnection()->prepareStatement(
		"SELECT waybill_status FROM t_waybill WHERE waybill_id = ? AND enterprise_id = ? FOR UPDATE"));
	stmt->setUInt64(1, waybillId);
	stmt->setInt64(2, enterpriseId);
	std::unique_ptr<sql::ResultSet> rows(stmt->executeQuery());
	if (!rows->next()) throw std::invalid_argument("waybill not found");
	if (rows->getInt(1) >= 30)
		throw std::invalid_argument("waybill is cut off, load / unload is not allowed");
}

void WaybillVoucherDAO::updateVoucher(const WaybillVoucherDO& record)
{
	// The parent is locked. A no-op update is valid, SQL errors must roll back.
	std::unique_ptr<sql::PreparedStatement> stmt(sqlSession->getConnection()->prepareStatement(
		"UPDATE t_waybill_voucher SET attachment = ?, scene_attachment = ?, pound_list_attachment = ?, "
		"location = ?, longitude = NULLIF(?, ''), latitude = NULLIF(?, ''), create_time = ? "
		"WHERE waybill_voucher_id = ? AND waybill_id = ? AND type = ?"));
	stmt->setString(1, record.getAttachment());
	stmt->setString(2, record.getSceneAttachment());
	stmt->setString(3, record.getPoundListAttachment());
	stmt->setString(4, record.getLocation());
	stmt->setString(5, record.getLongitude());
	stmt->setString(6, record.getLatitude());
	stmt->setString(7, record.getCreateTime());
	stmt->setUInt64(8, record.getWaybillVoucherId());
	stmt->setUInt64(9, record.getWaybillId());
	stmt->setInt(10, record.getType());
	stmt->executeUpdate();
}

void WaybillVoucherDAO::updateWaybill(const WaybillVoucherDO& record, int64_t enterpriseId)
{
	const bool load = record.getType() == 1;
	std::string sql = load ? "UPDATE t_waybill SET load_time = ?" : "UPDATE t_waybill SET unload_time = ?";
	if (record.poundWeight)
		sql += load ? ", load_pound_list_quantity = ?" : ", unload_pound_list_quantity = ?";
	sql += " WHERE waybill_id = ? AND enterprise_id = ?";
	std::unique_ptr<sql::PreparedStatement> stmt(sqlSession->getConnection()->prepareStatement(sql));
	unsigned i = 1;
	stmt->setString(i++, record.getCreateTime());
	if (record.poundWeight) stmt->setDouble(i++, *record.poundWeight);
	stmt->setUInt64(i++, record.getWaybillId());
	stmt->setInt64(i, enterpriseId);
	stmt->executeUpdate();
}
