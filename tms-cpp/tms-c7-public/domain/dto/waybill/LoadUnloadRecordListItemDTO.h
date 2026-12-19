#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: yeyushengfan
 @Date: 2026/11/20

 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_LOAD_UNLOAD_RECORD_LIST_ITEM_DTO_H
#define WAYBILL_LOAD_UNLOAD_RECORD_LIST_ITEM_DTO_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class LoadUnloadRecordListItemDTO : public oatpp::DTO
{
    DTO_INIT(LoadUnloadRecordListItemDTO, DTO);

    DTO_FIELD(Int64, voucherId);
    DTO_FIELD_INFO(voucherId) { info->description = ZH_WORDS_GETTER("waybill.field.voucher-id"); }
    DTO_FIELD(Int32, type);
    DTO_FIELD_INFO(type) { info->description = ZH_WORDS_GETTER("waybill.field.load-unload-type"); }
    DTO_FIELD(String, location);
    DTO_FIELD_INFO(location) { info->description = ZH_WORDS_GETTER("waybill.field.location"); }
    DTO_FIELD(String, operateTime);
    DTO_FIELD_INFO(operateTime) { info->description = ZH_WORDS_GETTER("waybill.field.operate-time"); }
};

class LoadUnloadRecordListDTO : public oatpp::DTO
{
    DTO_INIT(LoadUnloadRecordListDTO, DTO);
    DTO_FIELD(List<LoadUnloadRecordListItemDTO::Wrapper>, rows) =
        List<LoadUnloadRecordListItemDTO::Wrapper>::createShared();
    DTO_FIELD_INFO(rows) { info->description = ZH_WORDS_GETTER("waybill.field.record-list"); }
};

#include OATPP_CODEGEN_END(DTO)

#endif // WAYBILL_LOAD_UNLOAD_RECORD_LIST_ITEM_DTO_H
