/*
 Copyright Zero One Star. All rights reserved.

 @Author: bugui
 @Date: 2026/11/28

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
#include "WaybillDAO_bugui.h"
#include "Mapper.h"

namespace
{
	// Maps the projection columns of the void snapshot, in the same order as the SELECT list.
	class WaybillVoidSnapshotMapper : public Mapper<WaybillVoidSnapshot>
	{
	public:
		WaybillVoidSnapshot mapper(ResultSet* resultSet) const override
		{
			WaybillVoidSnapshot data;
			data.waybillId = resultSet->getInt64(1);
			data.waybillStatus = resultSet->getInt(2);
			data.submitReceiveFlag = resultSet->getInt(3);
			data.enterpriseId = resultSet->getInt64(4);
			data.remark = resultSet->getString(5);
			data.waybillNumber = resultSet->getString(6);
			return data;
		}
	};

	class WaybillSettleSnapshotMapper : public Mapper<WaybillSettleSnapshot>
	{
	public:
		WaybillSettleSnapshot mapper(ResultSet* resultSet) const override
		{
			WaybillSettleSnapshot data;
			data.waybillId = resultSet->getInt64(1);
			data.orderId = resultSet->getInt64(2);
			data.shipperId = resultSet->getInt64(3);
			data.driverId = resultSet->getInt64(4);
			data.vehicleId = resultSet->getInt64(5);
			data.fleetId = resultSet->getInt64(6);
			data.enterpriseId = resultSet->getInt64(7);
			data.waybillStatus = resultSet->getInt(8);
			data.settleType = resultSet->getInt(9);
			data.orderType = resultSet->getInt(10);
			data.waybillNumber = resultSet->getString(11);
			data.payableCashAmount = resultSet->getString(12);
			data.payableOilCardAmount = resultSet->getString(13);
			data.cashPayStatus = resultSet->getInt(14);
			return data;
		}
	};

	class WaybillCostRowMapper : public Mapper<WaybillCostRow>
	{
	public:
		WaybillCostRow mapper(ResultSet* resultSet) const override
		{
			WaybillCostRow data;
			data.waybillCostId = resultSet->getInt64(1);
			data.costItemId = resultSet->getInt64(2);
			data.costItemType = resultSet->getInt(3);
			data.costItemCategory = resultSet->getInt(4);
			data.costItemName = resultSet->getString(5);
			data.costAmount = resultSet->getString(6);
			data.remark = resultSet->getString(7);
			return data;
		}
	};

	class OilCardSnapshotMapper : public Mapper<OilCardSnapshot>
	{
	public:
		OilCardSnapshot mapper(ResultSet* resultSet) const override
		{
			OilCardSnapshot data;
			data.oilCardId = resultSet->getInt64(1);
			data.enterpriseId = resultSet->getInt64(2);
			data.masterOilCardId = resultSet->getInt64(3);
			data.oilCardNo = resultSet->getString(4);
			data.masterEnterpriseId = resultSet->getInt64(5);
			data.masterOilCardNo = resultSet->getString(6);
			data.deletedFlag = resultSet->getInt(7);
			data.disabledFlag = resultSet->getInt(8);
			return data;
		}
	};

	// Reads a single decimal column as text, so no precision is lost.
	class DecimalMapper : public Mapper<std::string>
	{
	public:
		std::string mapper(ResultSet* resultSet) const override
		{
			return resultSet->getString(1);
		}
	};

	// Column list of the void snapshot, shared by the two selectors.
	const char* VOID_COLUMNS =
		"waybill_id, waybill_status, submit_receive_flag, enterprise_id, remark, waybill_number";

	// Column list of the settlement snapshot, shared by the two selectors.
	const char* SETTLE_COLUMNS =
		"waybill_id, order_id, shipper_id, driver_id, vehicle_id, IFNULL(fleet_id, 0),"
		" enterprise_id, waybill_status, settle_type, order_type, waybill_number,"
		" payable_cash_amount, payable_oil_card_amount, IFNULL(cash_pay_status, 0)";

	// Cost category 15 means the cost item is settled by oil card (CostItemCategoryEnum).
	const char* COST_FILTER_CASH = " AND (cost_item_category <> 15 OR cost_item_category IS NULL)";
	const char* COST_FILTER_OIL_CARD = " AND cost_item_category = 15";
}

WaybillVoidSnapshot WaybillDAO_bugui::selectVoidSnapshot(const std::string& waybillNumber)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, waybillNumber);

	string sql = std::string("SELECT ") + VOID_COLUMNS + " FROM t_waybill WHERE waybill_number = ? LIMIT 1";
	return sqlSession->executeQueryOne<WaybillVoidSnapshot>(sql, WaybillVoidSnapshotMapper(), params);
}

WaybillVoidSnapshot WaybillDAO_bugui::selectVoidSnapshotById(std::int64_t waybillId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);

	string sql = std::string("SELECT ") + VOID_COLUMNS + " FROM t_waybill WHERE waybill_id = ? LIMIT 1";
	return sqlSession->executeQueryOne<WaybillVoidSnapshot>(sql, WaybillVoidSnapshotMapper(), params);
}

uint64_t WaybillDAO_bugui::countActivePayOrder(std::int64_t waybillId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);

	// pay_order_status 50 means cancelled, every other status still blocks the void action.
	string sql = "SELECT COUNT(*) FROM t_pay_order WHERE waybill_id = ? AND pay_order_status <> 50";
	return sqlSession->executeQueryNumerical(sql, params);
}

int WaybillDAO_bugui::updateToCancel(std::int64_t waybillId, const std::string& voidReason, bool hasRemark)
{
	SqlParams params;

	// remark is optional: keep the existing value when the caller did not pass a reason.
	string sql = "UPDATE t_waybill SET waybill_status = 50, update_time = NOW()";
	if (hasRemark)
	{
		sql += ", remark = ?";
		SQLPARAMS_PUSH(params, "s", std::string, voidReason);
	}
	sql += " WHERE waybill_id = ? AND waybill_status <> 50";
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);

	return sqlSession->executeUpdate(sql, params);
}

WaybillSettleSnapshot WaybillDAO_bugui::selectSettleSnapshot(const std::string& waybillNumber)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, waybillNumber);

	string sql = std::string("SELECT ") + SETTLE_COLUMNS + " FROM t_waybill WHERE waybill_number = ? LIMIT 1";
	return sqlSession->executeQueryOne<WaybillSettleSnapshot>(sql, WaybillSettleSnapshotMapper(), params);
}

WaybillSettleSnapshot WaybillDAO_bugui::selectSettleSnapshotById(std::int64_t waybillId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);

	string sql = std::string("SELECT ") + SETTLE_COLUMNS + " FROM t_waybill WHERE waybill_id = ? LIMIT 1";
	return sqlSession->executeQueryOne<WaybillSettleSnapshot>(sql, WaybillSettleSnapshotMapper(), params);
}

std::list<WaybillCostRow> WaybillDAO_bugui::selectSettleCosts(std::int64_t waybillId, bool oilCardCost)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);

	string sql = "SELECT waybill_cost_id, cost_item_id, cost_item_type, IFNULL(cost_item_category, 0),"
		" cost_item_name, cost_amount, IFNULL(remark, '') FROM t_waybill_cost WHERE waybill_id = ?";
	sql += oilCardCost ? COST_FILTER_OIL_CARD : COST_FILTER_CASH;
	return sqlSession->executeQuery<WaybillCostRow>(sql, WaybillCostRowMapper(), params);
}

std::string WaybillDAO_bugui::sumSettleCost(std::int64_t waybillId, bool oilCardCost)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);

	string sql = "SELECT COALESCE(SUM(cost_amount), 0) FROM t_waybill_cost WHERE waybill_id = ?";
	sql += oilCardCost ? COST_FILTER_OIL_CARD : COST_FILTER_CASH;
	return sqlSession->executeQueryOne<std::string>(sql, DecimalMapper(), params);
}

OilCardSnapshot WaybillDAO_bugui::selectOilCard(std::int64_t oilCardId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, oilCardId);

	// Join the master card so the recharge apply can store the master card company.
	string sql = "SELECT c.oil_card_id, IFNULL(c.enterprise_id, 0), c.master_oil_card_id, c.oil_card_no,"
		" IFNULL(m.enterprise_id, 0), IFNULL(m.oil_card_no, ''), c.deleted_flag, c.disabled_flag"
		" FROM t_oil_card c LEFT JOIN t_oil_card m ON m.oil_card_id = c.master_oil_card_id"
		" WHERE c.oil_card_id = ? LIMIT 1";
	return sqlSession->executeQueryOne<OilCardSnapshot>(sql, OilCardSnapshotMapper(), params);
}

bool WaybillDAO_bugui::isRechargeAmountAllowed(std::int64_t waybillId, const std::string& amount)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, amount);
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);

	// Aggregation stays inside a sub-query: MySQL 8 enables ONLY_FULL_GROUP_BY, and mixing
	// SUM(a.amount) with the non-aggregated w.payable_oil_card_amount in one SELECT is
	// rejected there - the driver turns that into "0", which reads as "quota exceeded".
	// Rejected (audit_status = 4) and cancelled (disabled_flag = 1) applications occupy nothing.
	string sql = "SELECT IF(COALESCE((SELECT SUM(a.amount) FROM t_waybill_oil_card_recharge_apply a"
		" WHERE a.waybill_id = w.waybill_id AND a.disabled_flag = 0 AND a.audit_status <> 4), 0) + ?"
		" <= w.payable_oil_card_amount, 1, 0)"
		" FROM t_waybill w WHERE w.waybill_id = ?";
	return sqlSession->executeQueryNumerical(sql, params) == 1;
}

uint64_t WaybillDAO_bugui::countRechargeApply(std::int64_t waybillId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);

	string sql = "SELECT COUNT(*) FROM t_waybill_oil_card_recharge_apply WHERE waybill_id = ?";
	return sqlSession->executeQueryNumerical(sql, params);
}

int WaybillDAO_bugui::insertRechargeApply(const RechargeApplyInsert& row)
{
	SqlParams params;

	// These two placeholders are the LAST two columns of the statement,
	// so their values are pushed at the end (see below).
	std::string masterCardIdValue = "NULL";
	if (row.masterOilCardId > 0)
	{
		masterCardIdValue = "?";
	}
	std::string masterCardNoValue = "NULL";
	if (!row.masterOilCardNo.empty())
	{
		masterCardNoValue = "?";
	}

	string sql = "INSERT INTO t_waybill_oil_card_recharge_apply (recharge_apply_id, recharge_apply_no,"
		" order_type, enterprise_id, master_oil_card_enterprise_id, oil_card_id, oil_card_no,"
		" waybill_id, driver_id, vehicle_id, amount, remark, recharge_attachment, audit_status,"
		" create_user_id, create_user_name, master_oil_card_id, master_oil_card_no)"
		" VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, 1, ?, ?, " + masterCardIdValue + ", " + masterCardNoValue + ")";

	SQLPARAMS_PUSH(params, "ll", int64_t, row.rechargeApplyId);
	SQLPARAMS_PUSH(params, "s", std::string, row.rechargeApplyNo);
	SQLPARAMS_PUSH(params, "i", int, row.orderType);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.enterpriseId);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.masterOilCardEnterpriseId);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.oilCardId);
	SQLPARAMS_PUSH(params, "s", std::string, row.oilCardNo);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.waybillId);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.driverId);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.vehicleId);
	SQLPARAMS_PUSH(params, "s", std::string, row.amount);
	SQLPARAMS_PUSH(params, "s", std::string, row.remark);
	SQLPARAMS_PUSH(params, "s", std::string, row.attachment);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.createUserId);
	SQLPARAMS_PUSH(params, "s", std::string, row.createUserName);
	// master_oil_card_id, master_oil_card_no are the last two columns in the SQL text.
	if (row.masterOilCardId > 0)
	{
		SQLPARAMS_PUSH(params, "ll", int64_t, row.masterOilCardId);
	}
	if (!row.masterOilCardNo.empty())
	{
		SQLPARAMS_PUSH(params, "s", std::string, row.masterOilCardNo);
	}

	return sqlSession->executeUpdate(sql, params);
}

int WaybillDAO_bugui::updatePayStatusAfterSettle(std::int64_t waybillId, std::int32_t payOrderType)
{
	SqlParams params;

	// 0 cash / 10 oil card. Only the type that was just settled moves to 10 (not paid).
	// pay_status follows the reference rule: when a side does not need payment, the other
	// side decides; otherwise the earlier stage of the two wins.
	SQLPARAMS_PUSH(params, "i", int, payOrderType);
	SQLPARAMS_PUSH(params, "i", int, payOrderType);
	SQLPARAMS_PUSH(params, "i", int, payOrderType);
	SQLPARAMS_PUSH(params, "i", int, payOrderType);
	SQLPARAMS_PUSH(params, "i", int, payOrderType);
	SQLPARAMS_PUSH(params, "i", int, payOrderType);
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);

	string sql = "UPDATE t_waybill SET"
		" cash_pay_status = IF(? = 0, 10, cash_pay_status),"
		" oil_card_pay_status = IF(? = 10, 10, oil_card_pay_status),"
		" pay_status = CASE"
		"  WHEN payable_oil_card_amount <= 0 THEN IF(? = 0, 10, cash_pay_status)"
		"  WHEN payable_cash_amount <= 0 THEN IF(? = 10, 10, oil_card_pay_status)"
		"  ELSE LEAST(IF(? = 0, 10, cash_pay_status), IF(? = 10, 10, oil_card_pay_status)) END"
		" WHERE waybill_id = ?";
	return sqlSession->executeUpdate(sql, params);
}

int WaybillDAO_bugui::updateCashPayStatusPaid(std::int64_t waybillId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);

	// The cash side is paid once the settlement is submitted; the condition makes the
	// update idempotent, so a duplicated request can not settle twice.
	string sql = "UPDATE t_waybill SET cash_pay_status = 1, update_time = NOW()"
		" WHERE waybill_id = ? AND IFNULL(cash_pay_status, 0) <> 1";
	return sqlSession->executeUpdate(sql, params);
}
