/*
 Copyright Zero One Star. All rights reserved.

 @Author: George_wang
 @Date: 2026/12/01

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
#include "WaybillDAO.h"
#include "dao/My/MyDAO.h"
#include "DbInit.h"
#include "id/SnowFlake.h"
#include "oatpp/web/protocol/http/Http.hpp"

namespace
{
	/**
	 * Borrow one connection from the pool and give it back automatically.
	 */
	auto acquireConnection()
	{
		auto pool = DbInit::getConnPool();
		auto conn = pool ? pool->GetConnection() : nullptr;
		OATPP_ASSERT_HTTP(conn, oatpp::web::protocol::http::Status::CODE_503, "Database unavailable");
		return std::shared_ptr<sql::Connection>(conn, [pool](sql::Connection* connection) {
			pool->ReleaseConnection(connection);
		});
	}

	/**
	 * Restore auto commit state and release the connection safely.
	 */
	struct AutoCommitGuard
	{
		sql::Connection* conn;
		bool original;
		explicit AutoCommitGuard(sql::Connection* c) : conn(c), original(c->getAutoCommit())
		{
			conn->setAutoCommit(false);
		}
		~AutoCommitGuard()
		{
			try { conn->setAutoCommit(original); }
			catch (...) { /* keep the destructor noexcept */ }
		}
	};
}

std::optional<WaybillStateRow> WaybillDAO::queryState(std::int64_t waybillId)
{
	auto conn = acquireConnection();

	// Only the four columns the business rules need.
	const std::string sql =
		"SELECT waybill_id, order_id, waybill_status, submit_receive_flag "
		"FROM t_waybill "
		"WHERE waybill_id = ?";

	std::unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(sql));
	stmt->setInt64(1, waybillId);

	std::unique_ptr<sql::ResultSet> rows(stmt->executeQuery());
	if (!rows->next())
	{
		return std::nullopt;
	}

	WaybillStateRow row;
	row.waybillId = rows->getInt64("waybill_id");
	row.orderId = rows->getInt64("order_id");
	row.waybillStatus = rows->getInt("waybill_status");
	row.submitReceiveFlag = rows->getInt("submit_receive_flag");
	return row;
}

std::optional<int> WaybillDAO::queryOrderBusinessType(std::int64_t orderId)
{
	auto conn = acquireConnection();

	const std::string sql =
		"SELECT business_type_code "
		"FROM t_order "
		"WHERE order_id = ?";

	std::unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(sql));
	stmt->setInt64(1, orderId);

	std::unique_ptr<sql::ResultSet> rows(stmt->executeQuery());
	if (!rows->next())
	{
		return std::nullopt;
	}
	return rows->getInt("business_type_code");
}

int WaybillDAO::updateLeadSeal(std::int64_t waybillId,
	const std::string& leadSealNumber,
	const std::string& previousLeadSealNumber, const std::string& updateTime)
{
	auto conn = acquireConnection();

    AutoCommitGuard guard(conn.get());
    try {
        std::unique_ptr<sql::PreparedStatement> lock(conn->prepareStatement("SELECT lead_seal_number FROM t_waybill WHERE waybill_id=? FOR UPDATE"));
        lock->setInt64(1, waybillId);
        std::unique_ptr<sql::ResultSet> row(lock->executeQuery());
        if (!row->next() || (!previousLeadSealNumber.empty() && row->getString(1).asStdString() != previousLeadSealNumber)) {
            conn->rollback();
            return 0;
        }
        row.reset();
        std::unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement("UPDATE t_waybill SET lead_seal_number=?, update_time=? WHERE waybill_id=?"));
        stmt->setString(1, leadSealNumber);
        stmt->setString(2, updateTime);
        stmt->setInt64(3, waybillId);
        stmt->executeUpdate();
        conn->commit();
        return 1;
    } catch (...) {
        conn->rollback();
        throw;
    }
}

int WaybillDAO::countVoucher(std::int64_t waybillId, int type)
{
	auto conn = acquireConnection();

	// COUNT(1) is enough, no column value is needed here.
	const std::string sql =
		"SELECT COUNT(1) "
		"FROM t_waybill_voucher "
		"WHERE waybill_id = ? AND type = ?";

	std::unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(sql));
	stmt->setInt64(1, waybillId);
	stmt->setInt(2, type);

	std::unique_ptr<sql::ResultSet> rows(stmt->executeQuery());
	if (!rows->next())
	{
		return 0;
	}
	return rows->getInt(1);
}

bool WaybillDAO::saveVoucherAndUpdateWaybill(std::int64_t waybillId,
	int type,
	const std::string& attachment,
	const std::string& sceneAttachment,
	const std::string& poundListAttachment,
	const std::string& location,
	double longitude,
	double latitude,
	bool hasLocation,
	double poundQuantity,
	bool hasPoundQuantity)
{
	auto conn = acquireConnection();

	// Two statements must succeed or fail together, so wrap them in one transaction.
	AutoCommitGuard guard(conn.get());

	try
	{
		{
			// The primary key is not AUTO_INCREMENT in this schema,
			// so the id is generated by the project snowflake component.
			const std::uint64_t voucherId = SnowFlake::getInstance()->nextId();

			const std::string insertSql =
				"INSERT INTO t_waybill_voucher "
				"(waybill_voucher_id, waybill_id, type, attachment, scene_attachment, pound_list_attachment, "
				" location, longitude, latitude, adcode, "
				" create_user_id, create_user_name, create_user_type, create_user_type_desc, create_time) "
				"VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, NULL, ?, ?, ?, ?, NOW())";

			std::unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(insertSql));
			int index = 1;
			stmt->setString(index++, std::to_string(voucherId));
			stmt->setInt64(index++, waybillId);
			stmt->setInt(index++, type);
			stmt->setString(index++, attachment);

			if (sceneAttachment.empty()) stmt->setNull(index++, sql::DataType::VARCHAR);
			else stmt->setString(index++, sceneAttachment);

			if (poundListAttachment.empty()) stmt->setNull(index++, sql::DataType::VARCHAR);
			else stmt->setString(index++, poundListAttachment);

			if (hasLocation)
			{
				stmt->setString(index++, location);
				stmt->setDouble(index++, longitude);
				stmt->setDouble(index, latitude);
				index++;
			}
			else
			{
				stmt->setNull(index++, sql::DataType::VARCHAR);
				stmt->setNull(index++, sql::DataType::DOUBLE);
				stmt->setNull(index, sql::DataType::DOUBLE);
				index++;
			}

			// The voucher is written by the system account for now,
			// because the controller layer does not pass the login payload yet.
			stmt->setInt64(index++, 0);
			stmt->setString(index++, "system");
			stmt->setInt(index++, 0);
			stmt->setString(index, "system");

			stmt->executeUpdate();
		}

		{
			// Loading writes deliver_goods_time + load weight,
			// unloading writes receive_goods_time + unload weight.
			const bool isLoading = (type == 1);
			std::string updateSql = isLoading
				? "UPDATE t_waybill SET deliver_goods_time = NOW(), load_pound_list_quantity = ? WHERE waybill_id = ?"
				: "UPDATE t_waybill SET receive_goods_time = NOW(), unload_pound_list_quantity = ? WHERE waybill_id = ?";

			std::unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(updateSql));
			if (hasPoundQuantity)
			{
				stmt->setDouble(1, poundQuantity);
			}
			else
			{
				stmt->setNull(1, sql::DataType::DECIMAL);
			}
			stmt->setInt64(2, waybillId);
			stmt->executeUpdate();
		}

		conn->commit();
		return true;
	}
	catch (...)
	{
		conn->rollback();
		throw;
	}
}

namespace {
using VoucherStatement = std::unique_ptr<sql::PreparedStatement>;
using Rows = std::unique_ptr<sql::ResultSet>;

LoadUnloadDetailDTO::Wrapper readVoucher(sql::Connection& conn, std::uint64_t voucherId)
{
    VoucherStatement stmt(conn.prepareStatement(
        "SELECT v.*, CASE WHEN v.type=1 THEN w.load_pound_list_quantity ELSE w.unload_pound_list_quantity END AS weight "
        "FROM t_waybill_voucher v JOIN t_waybill w ON w.waybill_id=v.waybill_id WHERE v.waybill_voucher_id=?"));
    stmt->setUInt64(1, voucherId);
    Rows rows(stmt->executeQuery());
    if (!rows->next()) throw std::runtime_error("Voucher not found");
    auto data = LoadUnloadDetailDTO::createShared();
    data->voucherId = voucherId;
    data->waybillId = rows->getUInt64("waybill_id");
    data->type = rows->getInt("type");
    data->location = rows->getString("location").asStdString();
    data->longitude = rows->getString("longitude").asStdString();
    data->latitude = rows->getString("latitude").asStdString();
    data->attachment = rows->getString("attachment").asStdString();
    data->sceneAttachment = rows->getString("scene_attachment").asStdString();
    data->poundListAttachment = rows->getString("pound_list_attachment").asStdString();
    data->operateTime = rows->getString("create_time").asStdString();
    data->poundWeight = rows->getDouble("weight");
    return data;
}
}

LoadUnloadDetailDTO::Wrapper WaybillDAO::getRecord(std::uint64_t voucherId)
{
    return readVoucher(*acquireConnection(), voucherId);
}

LoadUnloadRecordListDTO::Wrapper WaybillDAO::listRecords(std::uint64_t waybillId, int type)
{
    auto conn = acquireConnection();
    VoucherStatement stmt(conn->prepareStatement(
        "SELECT waybill_voucher_id,type,location,create_time FROM t_waybill_voucher "
        "WHERE waybill_id=? AND (?=0 OR type=?) ORDER BY create_time DESC,waybill_voucher_id DESC"));
    stmt->setUInt64(1, waybillId);
    stmt->setInt(2, type);
    stmt->setInt(3, type);
    Rows rows(stmt->executeQuery());
    auto result = LoadUnloadRecordListDTO::createShared();
    while (rows->next()) {
        auto item = LoadUnloadRecordListItemDTO::createShared();
        item->voucherId = rows->getUInt64(1);
        item->type = rows->getInt(2);
        item->location = rows->getString(3).asStdString();
        item->operateTime = rows->getString(4).asStdString();
        result->rows->push_back(item);
    }
    return result;
}

LoadUnloadDetailDTO::Wrapper WaybillDAO::writeRecord(const AddLoadUnloadDTO& dto, std::uint64_t voucherId, const PayloadDTO& payload)
{
    PtrFeedbackDO actor;
    if (!voucherId) {
        actor = MyDAO::open().selectFeedbackAuthor(std::stoll(payload.getId()), payload.getUsername());
        if (!actor) throw std::invalid_argument("Unknown voucher author");
    }
    auto conn = acquireConnection();
    AutoCommitGuard guard(conn.get());
    try {
        const auto waybillId = *dto.waybillId;
        const auto type = *dto.type;
        VoucherStatement lock(conn->prepareStatement("SELECT waybill_status FROM t_waybill WHERE waybill_id=? FOR UPDATE"));
        lock->setUInt64(1, waybillId);
        Rows state(lock->executeQuery());
        if (!state->next() || state->getInt(1) == 50) throw std::invalid_argument("Waybill is unavailable");
        state.reset();

        VoucherStatement existing(conn->prepareStatement(
            "SELECT waybill_voucher_id FROM t_waybill_voucher WHERE waybill_id=? AND type=? FOR UPDATE"));
        existing->setUInt64(1, waybillId);
        existing->setInt(2, type);
        Rows matches(existing->executeQuery());
        const bool adding = voucherId == 0;
        const bool found = matches->next();
        if (adding && found) throw std::invalid_argument("Voucher already exists");
        if (!adding && (!found || matches->getUInt64(1) != voucherId))
            throw std::invalid_argument("Voucher does not match waybill and type");
        matches.reset();
        if (adding) voucherId = SnowFlake::getInstance()->nextId();

        VoucherStatement save(conn->prepareStatement(adding ?
            "INSERT INTO t_waybill_voucher SET attachment=?, scene_attachment=?, pound_list_attachment=?, "
            "location=?, longitude=NULLIF(?,''), latitude=NULLIF(?,''), create_time=?, waybill_voucher_id=?, "
            "waybill_id=?, type=?, create_user_id=?, create_user_name=?, create_user_type=?, create_user_type_desc=?" :
            "UPDATE t_waybill_voucher SET attachment=?, scene_attachment=?, pound_list_attachment=?, "
            "location=?, longitude=NULLIF(?,''), latitude=NULLIF(?,''), create_time=? WHERE waybill_voucher_id=?"));
        save->setString(1, dto.attachment.getValue(""));
        save->setString(2, dto.sceneAttachment.getValue(""));
        save->setString(3, dto.poundListAttachment.getValue(""));
        save->setString(4, dto.location.getValue(""));
        save->setString(5, dto.longitude.getValue(""));
        save->setString(6, dto.latitude.getValue(""));
        save->setString(7, *dto.operateTime);
        save->setUInt64(8, voucherId);
        if (adding) {
            save->setUInt64(9, waybillId);
            save->setInt(10, type);
            save->setString(11, payload.getId());
            save->setString(12, payload.getUsername());
            save->setInt(13, actor->getCreateUserType());
            save->setString(14, ZH_WORDS_GETTER(actor->getCreateUserType() == 2 ? "my.feedback.driver" : "my.feedback.employee"));
        }
        save->executeUpdate();
        VoucherStatement weight(conn->prepareStatement(type == 1 ?
            "UPDATE t_waybill SET load_time=?, load_pound_list_quantity=? WHERE waybill_id=?" :
            "UPDATE t_waybill SET unload_time=?, unload_pound_list_quantity=? WHERE waybill_id=?"));
        weight->setString(1, *dto.operateTime);
        weight->setDouble(2, dto.poundWeight.getValue(0));
        weight->setUInt64(3, waybillId);
        weight->executeUpdate();
        auto result = readVoucher(*conn, voucherId);
        conn->commit();
        return result;
    } catch (...) {
        conn->rollback();
        throw;
    }
}
