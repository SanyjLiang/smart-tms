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
#ifndef _WAYBILL_DAO_BUGUI_H_
#define _WAYBILL_DAO_BUGUI_H_

#include "BaseDAO.h"
#include "../../domain/do/waybill/WaybillDO.h"

#include <cstdint>
#include <list>
#include <string>

/**
 * Minimal projection of t_waybill used by the cancel flow.
 */
struct WaybillVoidSnapshot
{
	std::int64_t waybillId = 0;
	std::int32_t waybillStatus = 0;
	std::int32_t submitReceiveFlag = 0;
	std::int64_t enterpriseId = 0;
	std::string remark;
	std::string waybillNumber;
};

/** Projection of t_waybill used by the payable settlement and oil card recharge flows. */
struct WaybillSettleSnapshot
{
	std::int64_t waybillId = 0;
	std::int64_t orderId = 0;
	std::int64_t shipperId = 0;
	std::int64_t driverId = 0;
	std::int64_t vehicleId = 0;
	std::int64_t fleetId = 0;
	std::int64_t enterpriseId = 0;
	std::int32_t waybillStatus = 0;
	std::int32_t settleType = 0;
	std::int32_t orderType = 1;
	std::string waybillNumber;
	std::string payableCashAmount;
	std::string payableOilCardAmount;
	std::int32_t cashPayStatus = 0;
};

/** One row of t_waybill_cost. */
struct WaybillCostRow
{
	std::int64_t waybillCostId = 0;
	std::int64_t costItemId = 0;
	std::int32_t costItemType = 0;
	std::int32_t costItemCategory = 0;
	std::string costItemName;
	std::string costAmount;
	std::string remark;
};

/** Projection of t_oil_card used to validate a recharge application. */
struct OilCardSnapshot
{
	std::int64_t oilCardId = 0;
	std::int64_t enterpriseId = 0;
	std::int64_t masterOilCardId = 0;
	std::int64_t masterEnterpriseId = 0;
	std::int32_t deletedFlag = 0;
	std::int32_t disabledFlag = 0;
	std::string oilCardNo;
	std::string masterOilCardNo;
};

/** Row to insert into t_waybill_oil_card_recharge_apply. */
struct RechargeApplyInsert
{
	std::int64_t rechargeApplyId = 0;
	std::int64_t enterpriseId = 0;
	std::int64_t masterOilCardEnterpriseId = 0;
	std::int64_t oilCardId = 0;
	std::int64_t waybillId = 0;
	std::int64_t driverId = 0;
	std::int64_t vehicleId = 0;
	std::int64_t createUserId = 0;
	std::int64_t masterOilCardId = 0;
	std::int32_t orderType = 1;
	std::string rechargeApplyNo;
	std::string oilCardNo;
	std::string masterOilCardNo;
	std::string amount;
	std::string remark;
	std::string attachment;
	std::string createUserName;
};

/**
 * Waybill data access for the three platform waybill endpoints.
 * Naming rules: pure SQL here, no business judgement.
 */
class WaybillDAO_bugui : public BaseDAO
{
public:
	// Load the void snapshot by waybill number. Returns waybillId == 0 when not found.
	WaybillVoidSnapshot selectVoidSnapshot(const std::string& waybillNumber);
	// Load the void snapshot by waybill id. Returns waybillId == 0 when not found.
	WaybillVoidSnapshot selectVoidSnapshotById(std::int64_t waybillId);
	// Count pay orders of this waybill that are still valid (pay_order_status <> 50).
	uint64_t countActivePayOrder(std::int64_t waybillId);
	// Set waybill_status to 50 (cancelled). remark is written only when hasRemark is true.
	int updateToCancel(std::int64_t waybillId, const std::string& voidReason, bool hasRemark);

	// Load the settlement snapshot by waybill number.
	WaybillSettleSnapshot selectSettleSnapshot(const std::string& waybillNumber);
	// Load the settlement snapshot by waybill id.
	WaybillSettleSnapshot selectSettleSnapshotById(std::int64_t waybillId);
	// oilCardCost true -> only cost_item_category = 15, false -> everything else.
	std::list<WaybillCostRow> selectSettleCosts(std::int64_t waybillId, bool oilCardCost);
	// COALESCE(SUM(cost_amount), 0) of the same filter, returned as a decimal string.
	std::string sumSettleCost(std::int64_t waybillId, bool oilCardCost);

	OilCardSnapshot selectOilCard(std::int64_t oilCardId);
	// True when already applied amount + amount does not exceed t_waybill.payable_oil_card_amount.
	bool isRechargeAmountAllowed(std::int64_t waybillId, const std::string& amount);
	// Number of recharge applications of the waybill, used to reject duplicated applications.
	uint64_t countRechargeApply(std::int64_t waybillId);

	int insertRechargeApply(const RechargeApplyInsert& row);
	// Mark the pay status of the given pay order type as 10 (not paid) and recompute pay_status.
	int updatePayStatusAfterSettle(std::int64_t waybillId, std::int32_t payOrderType);
	// Mark the cash side of the waybill as paid (cash_pay_status = 1).
	int updateCashPayStatusPaid(std::int64_t waybillId);
};

#endif // !_WAYBILL_DAO_BUGUI_H_
