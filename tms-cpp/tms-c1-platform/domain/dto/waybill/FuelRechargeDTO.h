#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: bugui
 @Date: 2026/11/20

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
#ifndef _FUEL_RECHARGE_DTO_
#define _FUEL_RECHARGE_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of the oil card recharge endpoint.
 * The recharge amount comes from the waybill oil card cost, it is not sent by the client.
 */
class FuelRechargeDTO : public oatpp::DTO
{
	DTO_INIT(FuelRechargeDTO, DTO);
	// Waybill id, primary key of table t_waybill
	API_DTO_FIELD_REQUIRE(UInt64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"), true);
	// Oil card id, primary key of table t_oil_card
	API_DTO_FIELD_REQUIRE(UInt64, oilCardId, ZH_WORDS_GETTER("waybill.field.oilCardId"), true);
	// Remark, at most 140 characters
	API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("waybill.field.remarkLimit"));
public:
	// Return an empty string when the request body is valid
	std::string validate() const
	{
		if (!waybillId || waybillId.getValue(0) == 0)
		{
			return "waybillId invalidate.";
		}
		if (!oilCardId || oilCardId.getValue(0) == 0)
		{
			return "oilCardId invalidate.";
		}
		if (remark && remark->size() > 140)
		{
			return "remark invalidate.";
		}
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_FUEL_RECHARGE_DTO_
