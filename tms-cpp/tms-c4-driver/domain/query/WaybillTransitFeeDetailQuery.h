#pragma once
#ifndef _WAYBILL_TRANSIT_FEE_DETAIL_QUERY_
#define _WAYBILL_TRANSIT_FEE_DETAIL_QUERY_

#include "../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query object for waybill transit cost detail.
 */
class WaybillTransitFeeDetailQuery : public oatpp::DTO
{
    DTO_INIT(WaybillTransitFeeDetailQuery, DTO);

    API_DTO_FIELD_DEFAULT(Int64, waybillId,
        ZH_WORDS_GETTER("waybillTransitFee.field.waybillId"));

    API_DTO_FIELD_DEFAULT(String, waybillNo,
        ZH_WORDS_GETTER("waybillTransitFee.field.waybillNo"));

    API_DTO_FIELD_DEFAULT(String, costType,
        ZH_WORDS_GETTER("waybillTransitFee.field.costType"));

    API_DTO_FIELD_DEFAULT(String, startTime,
        ZH_WORDS_GETTER("waybillTransitFee.field.startTime"));

    API_DTO_FIELD_DEFAULT(String, endTime,
        ZH_WORDS_GETTER("waybillTransitFee.field.endTime"));

public:
    std::string validate()
    {
        if (!waybillId)
        {
            return ZH_WORDS_GETTER("waybillTransitFee.error.waybillIdRequired");
        }

        if (startTime && endTime && *startTime > *endTime)
        {
            return ZH_WORDS_GETTER("waybillTransitFee.error.timeRangeInvalid");
        }

        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_TRANSIT_FEE_DETAIL_QUERY_
