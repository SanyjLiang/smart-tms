#pragma once
#ifndef _AVAILABLE_OIL_CARD_QUERY_
#define _AVAILABLE_OIL_CARD_QUERY_

#include "../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 查询车辆可用油卡条件
 */
class AvailableOilCardQuery : public oatpp::DTO
{
    DTO_INIT(AvailableOilCardQuery, DTO);

    // 车辆ID
    API_DTO_FIELD_DEFAULT(Int64, vehicleId,
        ZH_WORDS_GETTER("oilCard.field.vehicleId"));

public:
    std::string validate()
    {
        if (!vehicleId)
        {
            return "车辆不能为空";
        }
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_AVAILABLE_OIL_CARD_QUERY_