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
#ifndef _ETCPAY_DTO_
#define _ETCPAY_DTO_
#include "../../GlobalInclude.h"
#include "EtcPayAmount.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * ETC新增数据传输对象
 */
class EtcPayAddDTO : public oatpp::DTO
{
	DTO_INIT(EtcPayAddDTO, DTO);
	// 运单ID
	API_DTO_FIELD_DEFAULT(String, waybillId, ZH_WORDS_GETTER("etc-pay.field.waybillId"));
	// 车辆ID
	API_DTO_FIELD_REQUIRE(String, vehicleId, ZH_WORDS_GETTER("etc-pay.field.vehicleId"), true);
	// 分类ID
	API_DTO_FIELD_REQUIRE(String, categoryId, ZH_WORDS_GETTER("etc-pay.field.categoryId"), true);
	// 支付方式
	API_DTO_FIELD_REQUIRE(Int32, payMode, ZH_WORDS_GETTER("etc-pay.field.payMode"), true);
	// 支出金额，ETC 最多保留两位小数
	API_DTO_FIELD_REQUIRE(Float64, amount, ZH_WORDS_GETTER("etc-pay.field.amount"), true);
	// 凭证
	API_DTO_FIELD_REQUIRE(String, attachment, ZH_WORDS_GETTER("etc-pay.field.attachment"), true);
	// 备注
	API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("etc-pay.field.remark"));

public:
    // 校验请求格式，车辆归属、费用分类和锁费状态由 Service 查询数据库后校验。
    std::string validate() const
    {
        using namespace DriverCostValidation;
        for (const auto& error : {
            validateId(waybillId, "waybillId", false),
            validateId(vehicleId, "vehicleId"),
            validateId(categoryId, "categoryId"),
            validatePayMode(payMode, 3),
            validateExpense(amount, attachment, remark),
            EtcPayAmount::validate(amount) })
        {
            if (!error.empty()) return error;
        }
        return "";
    }
};

/**
 * ETC修改数据传输对象
 */
class EtcPayModifyDTO : public oatpp::DTO
{
    DTO_INIT(EtcPayModifyDTO, DTO);
    // ETC支出ID
    API_DTO_FIELD_REQUIRE(String, etcPayId, ZH_WORDS_GETTER("etc-pay.field.etcPayId"), true );
    // 支出金额，ETC 最多保留两位小数
    API_DTO_FIELD_REQUIRE(Float64,amount, ZH_WORDS_GETTER("etc-pay.field.amount"), true);
    // 凭证
    API_DTO_FIELD_REQUIRE(String, attachment, ZH_WORDS_GETTER("etc-pay.field.attachment"), true);
    // 备注
    API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("etc-pay.field.remark"));

public:
    // 编辑接口只校验允许修改的字段，不要求重复提交车辆和费用分类。
    std::string validate() const
    {
        const std::string error = DriverCostValidation::validateId(etcPayId, "etcPayId");
        if (!error.empty()) return error;
        const auto expenseError = DriverCostValidation::validateExpense(amount, attachment, remark);
        if (!expenseError.empty()) return expenseError;
        return EtcPayAmount::validate(amount);
    }
};

// 用于响应的完整 ETC 数据
class EtcPayDTO : public EtcPayAddDTO
{
	DTO_INIT(EtcPayDTO, EtcPayAddDTO);
	// ETC支出ID
	API_DTO_FIELD_REQUIRE(String, etcPayId, ZH_WORDS_GETTER("etc-pay.field.etcPayId"), true);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_ETCPAY_DTO_