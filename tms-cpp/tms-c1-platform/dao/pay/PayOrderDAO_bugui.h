#pragma once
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
#ifndef _PAY_ORDER_DAO_BUGUI_H_
#define _PAY_ORDER_DAO_BUGUI_H_

#include "BaseDAO.h"

#include <cstdint>
#include <string>

/** Row to insert into t_pay_order. */
struct PayOrderInsert
{
	std::int64_t payOrderId = 0;
	std::int64_t waybillId = 0;
	std::int64_t orderId = 0;
	std::int64_t shipperId = 0;
	std::int64_t driverId = 0;
	std::int64_t vehicleId = 0;
	std::int64_t fleetId = 0;		// 0 means NULL
	std::int64_t oilCardId = 0;		// 0 means NULL
	std::int64_t enterpriseId = 0;
	std::int64_t createUserId = 0;
	std::int32_t payOrderType = 0;
	std::int32_t payOrderStatus = 10;
	std::int32_t orderType = 1;
	std::string payOrderNumber;
	std::string payableTotalAmount;
	std::string remark;
	std::string createUserName;
};

/** Row to insert into t_pay_order_cost. */
struct PayOrderCostInsert
{
	std::int64_t payOrderCostId = 0;
	std::int64_t payOrderId = 0;
	std::int64_t waybillId = 0;
	std::int64_t waybillCostId = 0;
	std::int64_t costItemId = 0;
	std::int32_t costItemType = 0;
	std::int32_t costItemCategory = 0;
	std::string costItemName;
	std::string remark;
	std::string costAmount;
};

/** Receiver bank of a cash pay order. */
struct BankInfo
{
	bool found = false;
	std::string bankType;
	std::string bankName;
	std::string branchName;
	std::string accountName;
	std::string accountNo;
};

/**
 * Pay order data access: duplicate check, inserts and receiver bank lookup.
 */
class PayOrderDAO_bugui : public BaseDAO
{
public:
	// True when the waybill already has a pay order of this type that is not cancelled.
	bool existsActivePayOrder(std::int64_t waybillId, std::int32_t payOrderType);
	int insertPayOrder(const PayOrderInsert& row);
	int insertPayOrderCost(const PayOrderCostInsert& row);
	// settleType 10 -> driver bank, 20 -> fleet bank.
	BankInfo selectReceiverBank(std::int32_t settleType, std::int64_t bankId);
	int insertPayOrderReceive(std::int64_t payOrderReceiveId, std::int64_t payOrderId, const BankInfo& bank);
};

#endif // !_PAY_ORDER_DAO_BUGUI_H_
