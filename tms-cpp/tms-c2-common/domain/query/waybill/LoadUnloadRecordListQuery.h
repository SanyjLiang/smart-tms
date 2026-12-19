#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/21

 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_LOAD_UNLOAD_RECORD_LIST_QUERY_H
#define WAYBILL_LOAD_UNLOAD_RECORD_LIST_QUERY_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class LoadUnloadRecordListQuery : public oatpp::DTO
{
    DTO_INIT(LoadUnloadRecordListQuery, DTO);

    DTO_FIELD(UInt64, waybillId);
    DTO_FIELD_INFO(waybillId)
    {
        info->description = ZH_WORDS_GETTER("waybill.field.waybillId");
        info->required = true;
    }
    DTO_FIELD(Int32, type);
    DTO_FIELD_INFO(type)
    {
        info->description = ZH_WORDS_GETTER("waybill.field.loadUnloadType");
        info->required = false;
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // WAYBILL_LOAD_UNLOAD_RECORD_LIST_QUERY_H
