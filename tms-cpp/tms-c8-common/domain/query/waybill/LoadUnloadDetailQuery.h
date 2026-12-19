#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/21

 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_LOAD_UNLOAD_DETAIL_QUERY_H
#define WAYBILL_LOAD_UNLOAD_DETAIL_QUERY_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class LoadUnloadDetailQuery : public oatpp::DTO
{
    DTO_INIT(LoadUnloadDetailQuery, DTO);

    DTO_FIELD(UInt64, voucherId);
    DTO_FIELD_INFO(voucherId)
    {
        info->description = ZH_WORDS_GETTER("waybill.field.voucherId");
        info->required = true;
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // WAYBILL_LOAD_UNLOAD_DETAIL_QUERY_H
