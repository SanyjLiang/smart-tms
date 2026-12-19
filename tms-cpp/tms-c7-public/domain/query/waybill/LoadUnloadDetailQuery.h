#pragma once

#ifndef WAYBILL_LOAD_UNLOAD_DETAIL_QUERY_H
#define WAYBILL_LOAD_UNLOAD_DETAIL_QUERY_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class LoadUnloadDetailQuery : public oatpp::DTO
{
    DTO_INIT(LoadUnloadDetailQuery, DTO);

    DTO_FIELD(Int64, voucherId) = 20001;
    DTO_FIELD_INFO(voucherId)
    {
        info->description = ZH_WORDS_GETTER("waybill.field.voucher-id");
        info->required = true;
    }

public:
    
    std::string validate()
    {
       
        if (!voucherId || voucherId.getValue(0) <= 0)
            return "voucher_id is required and must be positive.";
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif 
