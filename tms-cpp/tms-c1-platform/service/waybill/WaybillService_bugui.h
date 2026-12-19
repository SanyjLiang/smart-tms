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
#ifndef _WAYBILL_SERVICE_BUGUI_H_
#define _WAYBILL_SERVICE_BUGUI_H_

#include "domain/dto/PayloadDTO.h"
#include "../../domain/dto/waybill/WaybillVoidDTO.h"
#include "../../domain/dto/waybill/PayableSettleDTO.h"
#include "../../domain/dto/waybill/FuelRechargeDTO.h"
#include "../../domain/vo/waybill/WaybillStatusVO.h"

#include <string>

/**
 * Business rules of the three platform waybill endpoints.
 * Every method throws std::runtime_error with a readable message when a
 * business rule is not satisfied; the controller turns it into code 9999.
 */
class WaybillService_bugui
{
public:
	// Cancel the waybill: status -> 50
	WaybillVoidVO::Wrapper voidWaybill(const WaybillVoidDTO::Wrapper& dto, const PayloadDTO& payload);
	// Create the cash pay order, write the receiving bank and mark the waybill as paid
	PayableSettleVO::Wrapper settlePayable(const PayableSettleDTO::Wrapper& dto, const PayloadDTO& payload);
	// Create the oil card recharge application of the waybill
	FuelRechargeVO::Wrapper rechargeOilCard(const FuelRechargeDTO::Wrapper& dto, const PayloadDTO& payload);
};

#endif // !_WAYBILL_SERVICE_BUGUI_H_
