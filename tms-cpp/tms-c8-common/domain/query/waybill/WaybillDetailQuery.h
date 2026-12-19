#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/21

 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_DETAIL_QUERY_H
#define WAYBILL_DETAIL_QUERY_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class WaybillDetailQuery : public oatpp::DTO
{
    DTO_INIT(WaybillDetailQuery, DTO);

    DTO_FIELD(UInt64, waybillId);
    DTO_FIELD_INFO(waybillId)
    {
        info->description = ZH_WORDS_GETTER("waybill.field.waybillId");
        info->required = true;
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // WAYBILL_DETAIL_QUERY_H
