#pragma once
#ifndef _WAYBILL_DETAIL_INFO_QUERY_H_
#define _WAYBILL_DETAIL_INFO_QUERY_H_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class WaybillDetailInfoQuery : public oatpp::DTO
{
    DTO_INIT(WaybillDetailInfoQuery, DTO);

    API_DTO_FIELD_REQUIRE(
        UInt64,
        waybillId,
        ZH_WORDS_GETTER("home.waybill_detail.waybill_id"),
        true
    );
public:
    std::string validate()
    {
        if (!waybillId || waybillId.getValue(0) == 0)
        {
            return "waybillId invalidate.";
        }

        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_DETAIL_INFO_QUERY_H_
