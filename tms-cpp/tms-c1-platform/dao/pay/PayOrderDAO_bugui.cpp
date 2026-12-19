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
#include "PayOrderDAO_bugui.h"
#include "Mapper.h"

namespace
{
	class BankInfoMapper : public Mapper<BankInfo>
	{
	public:
		BankInfo mapper(ResultSet* resultSet) const override
		{
			BankInfo bank;
			bank.found = true;
			bank.bankType = resultSet->getString(1);
			bank.bankName = resultSet->getString(2);
			bank.branchName = resultSet->getString(3);
			bank.accountName = resultSet->getString(4);
			bank.accountNo = resultSet->getString(5);
			return bank;
		}
	};
}

bool PayOrderDAO_bugui::existsActivePayOrder(std::int64_t waybillId, std::int32_t payOrderType)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);
	SQLPARAMS_PUSH(params, "i", int, payOrderType);

	// Status 50 = cancelled, any other status still counts as an existing application.
	string sql = "SELECT COUNT(*) FROM t_pay_order WHERE waybill_id = ? AND pay_order_type = ?"
		" AND pay_order_status <> 50";
	return sqlSession->executeQueryNumerical(sql, params) > 0;
}

int PayOrderDAO_bugui::insertPayOrder(const PayOrderInsert& row)
{
	SqlParams params;

	// fleet_id and oil_card_id are nullable: write a real NULL instead of 0.
	// The two placeholders sit in the MIDDLE of the statement, so the values must be
	// pushed after vehicle_id (see below). Pushing them here shifts every later value
	// by one column - that is how pay_order_number once landed in order_id.
	std::string fleetValue = "NULL";
	if (row.fleetId > 0)
	{
		fleetValue = "?";
	}
	std::string oilCardValue = "NULL";
	if (row.oilCardId > 0)
	{
		oilCardValue = "?";
	}

	string sql = "INSERT INTO t_pay_order (pay_order_id, pay_order_number, order_id, order_type,"
		" waybill_id, pay_order_type, enterprise_id, shipper_id, driver_id, vehicle_id,"
		" fleet_id, oil_card_id, payable_total_amount, paid_total_amount, audit_status,"
		" pay_order_status, verification_flag, remark, create_user_id, create_user_name)"
		" VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, " + fleetValue + ", " + oilCardValue + ","
		" ?, '0.0000', 1, ?, 0, ?, ?, ?)";

	SQLPARAMS_PUSH(params, "ll", int64_t, row.payOrderId);
	SQLPARAMS_PUSH(params, "s", std::string, row.payOrderNumber);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.orderId);
	SQLPARAMS_PUSH(params, "i", int, row.orderType);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.waybillId);
	SQLPARAMS_PUSH(params, "i", int, row.payOrderType);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.enterpriseId);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.shipperId);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.driverId);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.vehicleId);
	// Order follows the SQL text: vehicle_id, fleet_id, oil_card_id, payable_total_amount,
	// audit_status, pay_order_status, verification_flag, remark, create_user_id, create_user_name.
	if (row.fleetId > 0)
	{
		SQLPARAMS_PUSH(params, "ll", int64_t, row.fleetId);
	}
	if (row.oilCardId > 0)
	{
		SQLPARAMS_PUSH(params, "ll", int64_t, row.oilCardId);
	}
	SQLPARAMS_PUSH(params, "s", std::string, row.payableTotalAmount);
	SQLPARAMS_PUSH(params, "i", int, row.payOrderStatus);
	SQLPARAMS_PUSH(params, "s", std::string, row.remark);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.createUserId);
	SQLPARAMS_PUSH(params, "s", std::string, row.createUserName);

	return sqlSession->executeUpdate(sql, params);
}

int PayOrderDAO_bugui::insertPayOrderCost(const PayOrderCostInsert& row)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, row.payOrderCostId);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.payOrderId);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.waybillId);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.waybillCostId);
	SQLPARAMS_PUSH(params, "ll", int64_t, row.costItemId);
	SQLPARAMS_PUSH(params, "i", int, row.costItemType);
	SQLPARAMS_PUSH(params, "i", int, row.costItemCategory);
	SQLPARAMS_PUSH(params, "s", std::string, row.costItemName);
	SQLPARAMS_PUSH(params, "s", std::string, row.remark);
	SQLPARAMS_PUSH(params, "s", std::string, row.costAmount);

	string sql = "INSERT INTO t_pay_order_cost (pay_order_cost_id, pay_order_id, waybill_id,"
		" waybill_cost_id, cost_item_id, cost_item_type, cost_item_category, cost_item_name,"
		" remark, cost_amount) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)";
	return sqlSession->executeUpdate(sql, params);
}

BankInfo PayOrderDAO_bugui::selectReceiverBank(std::int32_t settleType, std::int64_t bankId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, bankId);

	// settle_type 10 = driver, 20 = fleet (t_waybill.settle_type comment).
	const bool byDriver = (settleType == 10);
	string sql = byDriver
		? "SELECT bank_type, bank_name, bank_branch_name, account_name, bank_account"
		  " FROM t_driver_bank WHERE bank_id = ? AND deleted_flag = 0 LIMIT 1"
		: "SELECT bank_type, bank_name, bank_branch_name, account_name, bank_account"
		  " FROM t_fleet_bank WHERE bank_id = ? AND deleted_flag = 0 LIMIT 1";
	return sqlSession->executeQueryOne<BankInfo>(sql, BankInfoMapper(), params);
}

int PayOrderDAO_bugui::insertPayOrderReceive(std::int64_t payOrderReceiveId, std::int64_t payOrderId, const BankInfo& bank)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, payOrderReceiveId);
	SQLPARAMS_PUSH(params, "ll", int64_t, payOrderId);
	SQLPARAMS_PUSH(params, "s", std::string, bank.bankType);
	SQLPARAMS_PUSH(params, "s", std::string, bank.bankName);
	SQLPARAMS_PUSH(params, "s", std::string, bank.branchName);
	SQLPARAMS_PUSH(params, "s", std::string, bank.accountName);
	SQLPARAMS_PUSH(params, "s", std::string, bank.accountNo);

	string sql = "INSERT INTO t_pay_order_receive (pay_order_receive_id, pay_order_id,"
		" receive_bank_type, receive_bank_name, receive_bank_branch_name,"
		" receive_account_name, receive_bank_account) VALUES (?, ?, ?, ?, ?, ?, ?)";
	return sqlSession->executeUpdate(sql, params);
}
