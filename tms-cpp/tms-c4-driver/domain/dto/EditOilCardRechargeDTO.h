#pragma once
#ifndef _EDIT_OIL_CARD_RECHARGE_DTO_
#define _EDIT_OIL_CARD_RECHARGE_DTO_

#include "../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Edit oil card recharge request body.
 */
class EditOilCardRechargeDTO : public oatpp::DTO
{
    DTO_INIT(EditOilCardRechargeDTO, DTO);

    API_DTO_FIELD_DEFAULT(Int64, rechargeApplyId,
        ZH_WORDS_GETTER("oilCardRecharge.field.rechargeApplyId"));

    API_DTO_FIELD_DEFAULT(Int64, vehicleId,
        ZH_WORDS_GETTER("oilCardRecharge.field.vehicleId"));

    API_DTO_FIELD_DEFAULT(Int64, oilCardId,
        ZH_WORDS_GETTER("oilCardRecharge.field.oilCardId"));

    API_DTO_FIELD_DEFAULT(Float64, amount,
        ZH_WORDS_GETTER("oilCardRecharge.field.amount"));

    API_DTO_FIELD_DEFAULT(String, voucher,
        ZH_WORDS_GETTER("oilCardRecharge.field.voucher"));

    API_DTO_FIELD_DEFAULT(String, remark,
        ZH_WORDS_GETTER("oilCardRecharge.field.remark"));

public:
    std::string validate()
    {
        if (!rechargeApplyId)
        {
            return ZH_WORDS_GETTER("oilCardRecharge.error.rechargeApplyIdRequired");
        }

        if (!vehicleId)
        {
            return ZH_WORDS_GETTER("oilCardRecharge.error.vehicleIdRequired");
        }

        if (!oilCardId)
        {
            return ZH_WORDS_GETTER("oilCardRecharge.error.oilCardIdRequired");
        }

        if (!amount || *amount <= 0)
        {
            return ZH_WORDS_GETTER("oilCardRecharge.error.amountRequired");
        }

        if (!voucher || voucher->empty())
        {
            return ZH_WORDS_GETTER("oilCardRecharge.error.voucherRequired");
        }

        if (remark && remark->size() > 140)
        {
            return ZH_WORDS_GETTER("oilCardRecharge.error.remarkTooLong");
        }

        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_EDIT_OIL_CARD_RECHARGE_DTO_
