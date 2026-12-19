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
#ifndef _UREAPAY_DTO_
#define _UREAPAY_DTO_

#include "../../GlobalInclude.h"
#include "UreaPayAmount.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class UreaPayAddDTO : public oatpp::DTO
{
    DTO_INIT(UreaPayAddDTO, DTO);

    // 运单ID
    API_DTO_FIELD_DEFAULT(String, waybillId, ZH_WORDS_GETTER("urea-pay.field.waybillId"));
    // 车辆ID
    API_DTO_FIELD_REQUIRE(String, vehicleId, ZH_WORDS_GETTER("urea-pay.field.vehicleId"), true);
    // 油卡ID
    API_DTO_FIELD_DEFAULT(String, oilCardId, ZH_WORDS_GETTER("urea-pay.field.oilCardId"));
    // 分类ID
    API_DTO_FIELD_REQUIRE(String, categoryId, ZH_WORDS_GETTER("urea-pay.field.categoryId"), true );
    // 支付方式
    API_DTO_FIELD_REQUIRE(Int32, payMode, ZH_WORDS_GETTER("urea-pay.field.payMode"), true);
    // 支出金额，最多两位小数
    API_DTO_FIELD_REQUIRE(Float64, amount, ZH_WORDS_GETTER("urea-pay.field.amount"), true);
    // 凭证
    API_DTO_FIELD_REQUIRE(String, attachment, ZH_WORDS_GETTER("urea-pay.field.attachment"), true);
    // 备注
    API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("urea-pay.field.remark"));

public:
    // 油卡支付必须提供油卡 ID；卡片是否可用、余额是否足够由 Service 校验。
    std::string validate() const
    {
        using namespace DriverCostValidation;
        for (const auto& error : {
            validateId(waybillId, "waybillId", false),
            validateId(vehicleId, "vehicleId"),
            validateId(categoryId, "categoryId"),
            validatePayMode(payMode, 2),
            validateId(oilCardId, "oilCardId", payMode && payMode == 2),
            validateExpense(amount, attachment, remark),
            UreaPayAmount::validate(amount) })
        {
            if (!error.empty()) return error;
        }
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_UREAPAY_DTO_