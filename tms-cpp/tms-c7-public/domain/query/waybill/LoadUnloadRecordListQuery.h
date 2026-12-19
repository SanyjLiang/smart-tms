#pragma once

#ifndef WAYBILL_LOAD_UNLOAD_RECORD_LIST_QUERY_H
#define WAYBILL_LOAD_UNLOAD_RECORD_LIST_QUERY_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class LoadUnloadRecordListQuery : public oatpp::DTO
{
    DTO_INIT(LoadUnloadRecordListQuery, DTO);

    DTO_FIELD(Int64, waybillId) = 10001;
    DTO_FIELD_INFO(waybillId)
    {
        info->description = ZH_WORDS_GETTER("waybill.field.waybill-id");
        info->required = true;
    }
    DTO_FIELD(Int32, type) = 1;
    DTO_FIELD_INFO(type)
    {
        info->description = ZH_WORDS_GETTER("waybill.field.load-unload-type");
        info->required = false;
    }

public:
    
    std::string validate()
    {
       
        if (!waybillId || waybillId.getValue(0) <= 0)
            return "waybill_id is required and must be positive.";
        
        if (type && (type.getValue(0) != 1 && type.getValue(0) != 2))
            return "type must be 1 or 2.";
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif 
