#pragma once
#ifndef _APPLY_OIL_CARD_RECHARGE_DTO_
#define _APPLY_OIL_CARD_RECHARGE_DTO_

#include "../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Apply oil card recharge request body.
 */
class ApplyOilCardRechargeDTO : public oatpp::DTO
{
    DTO_INIT(ApplyOilCardRechargeDTO, DTO);

    API_DTO_FIELD_DEFAULT(Int64, vehicleId,
        ZH_WORDS_GETTER("oilCardRecharge.field.vehicleId"));

    API_DTO_FIELD_DEFAULT(Int64, oilCardId,
        ZH_WORDS_GETTER("oilCardRecharge.field.oilCardId"));

    API_DTO_FIELD_DEFAULT(Int64, waybillId,
        ZH_WORDS_GETTER("oilCardRecharge.field.waybillId"));

    API_DTO_FIELD_DEFAULT(String, voucher,
        ZH_WORDS_GETTER("oilCardRecharge.field.voucher"));

    API_DTO_FIELD_DEFAULT(Float64, amount,
        ZH_WORDS_GETTER("oilCardRecharge.field.amount"));

    API_DTO_FIELD_DEFAULT(String, remark,
        ZH_WORDS_GETTER("oilCardRecharge.field.remark"));

public:
    std::string validate()
    {
        if (!vehicleId)
        {
            return ZH_WORDS_GETTER("oilCardRecharge.error.vehicleIdRequired");
        }

        if (!oilCardId)
        {
            return ZH_WORDS_GETTER("oilCardRecharge.error.oilCardIdRequired");
        }

        if (!waybillId)
        {
            return ZH_WORDS_GETTER("oilCardRecharge.error.waybillIdRequired");
        }

        if (!voucher || voucher->empty())
        {
            return ZH_WORDS_GETTER("oilCardRecharge.error.voucherRequired");
        }

        if (!amount || *amount <= 0)
        {
            return ZH_WORDS_GETTER("oilCardRecharge.error.amountRequired");
        }

        if (remark && remark->size() > 140)
        {
            return ZH_WORDS_GETTER("oilCardRecharge.error.remarkTooLong");
        }

        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_APPLY_OIL_CARD_RECHARGE_DTO_
