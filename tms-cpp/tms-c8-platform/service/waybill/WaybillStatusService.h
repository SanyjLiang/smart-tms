#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/29 15:42:28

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
#ifndef _WAYBILL_STATUS_SERVICE_
#define _WAYBILL_STATUS_SERVICE_

#include "domain/vo/waybill/CompleteWaybillVO.h"
#include "domain/vo/waybill/CancelWaybillVO.h"
#include "domain/vo/waybill/PayableSettlementVO.h"
#include "domain/vo/waybill/OilCardRechargeVO.h"
#include <string>

/**
 * Business logic of the waybill status operations.
 * Every method throws std::runtime_error with a readable message when the
 * business rule is not satisfied.
 */
class WaybillStatusService
{
public:
	// Status values of t_waybill.waybill_status
	static const int STATUS_TRANSPORTING = 20;
	static const int STATUS_COMPLETED = 30;
	static const int STATUS_CANCELLED = 50;
	// cash_pay_status, 1 means the payable settlement is done
	static const int PAY_STATUS_PAID = 1;

	/**
	 * Complete one waybill, only the waybill in transport can be completed.
	 * @param waybillId waybill id
	 * @param completeTime complete time, format yyyy-MM-dd HH:mm:ss
	 */
	CompleteWaybillVO::Wrapper completeWaybill(uint64_t waybillId, const std::string& completeTime);

	/**
	 * Cancel one waybill. Every waybill except the cancelled one can be cancelled.
	 * @param waybillId waybill id
	 */
	CancelWaybillVO::Wrapper cancelWaybill(uint64_t waybillId);

	/**
	 * Submit the payable settlement of one waybill.
	 * A pay order and its receiving bank are created, and the waybill is marked as paid.
	 */
	PayableSettlementVO::Wrapper payableSettlement(uint64_t waybillId,
		const std::string& bankName, const std::string& accountName, const std::string& bankAccount,
		const std::string& remark, const std::string& operatorId, const std::string& operatorName);

	/**
	 * Submit one oil card recharge application for the waybill.
	 * The oil card cost is split from the payable settlement, so the settlement
	 * must not have been submitted yet.
	 */
	OilCardRechargeVO::Wrapper oilCardRecharge(uint64_t waybillId, uint64_t oilCardId,
		const std::string& remark, const std::string& operatorId, const std::string& operatorName);
};

#endif // !_WAYBILL_STATUS_SERVICE_
