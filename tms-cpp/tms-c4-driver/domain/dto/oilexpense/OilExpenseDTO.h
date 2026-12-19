#pragma once

/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 10:59:38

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
#ifndef _OilEXPENSE_DTO_
#define _OilEXPENSE_DTO_
#include "../../GlobalInclude.h"


#include OATPP_CODEGEN_BEGIN(DTO)


/**
 * 加油新增数据传输对象
 */
class OilExpenseAddDTO : public oatpp::DTO
{
	DTO_INIT(OilExpenseAddDTO, DTO);
	//支付方式
	API_DTO_FIELD_REQUIRE(String, payMode, ZH_WORDS_GETTER("oil-pay.field.payMode"), true);
	// 运单ID
	API_DTO_FIELD_DEFAULT(String, waybillId, ZH_WORDS_GETTER("oil-pay.field.waybillId"));
	// 司机ID
	API_DTO_FIELD_REQUIRE(String, driverId, ZH_WORDS_GETTER("oil-pay.field.driverId"), true);
	// 车辆ID
	API_DTO_FIELD_REQUIRE(String, vehicleId, ZH_WORDS_GETTER("oil-pay.field.vehicleId"), true);
	//油卡ID
	API_DTO_FIELD_DEFAULT(String, oilCardId, ZH_WORDS_GETTER("oil-pay.field.oilCardId"));
	// 金额
	API_DTO_FIELD_REQUIRE(Float64, amount, ZH_WORDS_GETTER("oil-pay.field.amount"), true);
	//升数
	API_DTO_FIELD_DEFAULT(Float64, oilConsumption, ZH_WORDS_GETTER("oil-pay.field.oilConsumption"));
	//凭证附件
	API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("oil-pay.field.attachment"));
	//备注
	API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("oil-pay.field.remark"));

public:
	// 数据校验
	std::string validate()
	{
		if (!payMode || payMode->empty())
			return "payMode invalidate.";
		if (payMode->size() != 1 || (payMode->c_str()[0] != '1' && payMode->c_str()[0] != '2'))
			return "payMode invalidate.";
		if (!driverId || driverId->empty())
			return "driverId invalidate.";
		if (!vehicleId || vehicleId->empty())
			return "vehicleId invalidate.";
		if (payMode->c_str()[0] == '2' && (!oilCardId || oilCardId->empty()))
			return "oilCardId invalidate.";
		if (!amount || amount.getValue(0) <= 0)
			return "amount invalidate.";
		return "";
	}
};

/**
 * 加油传输对象(修改/查看加油费用)
 */
class OilExpenseDTO : public OilExpenseAddDTO
{
	DTO_INIT(OilExpenseDTO, OilExpenseAddDTO);
	
	//油费支出ID
	API_DTO_FIELD_REQUIRE(String, oilpayId, ZH_WORDS_GETTER("oil-pay.field.oilpayId"), true);

public:
	// 数据校验
	std::string validate()
	{
		if (!oilpayId || oilpayId->empty())
			return "oilpayId invalidate.";

		bool hasModifyField = false;
		if (waybillId && !waybillId->empty())
			hasModifyField = true;
		if (oilCardId && !oilCardId->empty())
			hasModifyField = true;
		if (payMode && !payMode->empty())
		{
			if (payMode->size() != 1 || (payMode->c_str()[0] != '1' && payMode->c_str()[0] != '2'))
				return "payMode invalidate.";
			if (payMode->c_str()[0] == '2' && (!oilCardId || oilCardId->empty()))
				return "oilCardId invalidate.";
			hasModifyField = true;
		}
		if (amount)
		{
			if (amount.getValue(0) <= 0)
				return "amount invalidate.";
			hasModifyField = true;
		}
		if (oilConsumption)
		{
			if (oilConsumption.getValue(0) < 0)
				return "oilConsumption invalidate.";
			hasModifyField = true;
		}
		if (attachment && !attachment->empty())
			hasModifyField = true;
		if (remark && !remark->empty())
			hasModifyField = true;

		if (!hasModifyField)
			return "at least one field must be provided to modify";
		return "";
	}
};


#include OATPP_CODEGEN_END(DTO)
#endif // !_OilEXPENSE_DTO_
