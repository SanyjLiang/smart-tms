#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/21

 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_LOAD_UNLOAD_RECORD_LIST_ITEM_DTO_H
#define WAYBILL_LOAD_UNLOAD_RECORD_LIST_ITEM_DTO_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class LoadUnloadRecordListItemDTO : public oatpp::DTO
{
    DTO_INIT(LoadUnloadRecordListItemDTO, DTO);

    DTO_FIELD(UInt64, voucherId);
    DTO_FIELD_INFO(voucherId) { info->description = ZH_WORDS_GETTER("waybill.field.voucherId"); }
    DTO_FIELD(Int32, type);
    DTO_FIELD_INFO(type) { info->description = ZH_WORDS_GETTER("waybill.field.loadUnloadType"); }
    DTO_FIELD(String, location);
    DTO_FIELD_INFO(location) { info->description = ZH_WORDS_GETTER("waybill.field.location"); }
    DTO_FIELD(String, operateTime);
    DTO_FIELD_INFO(operateTime) { info->description = ZH_WORDS_GETTER("waybill.field.operateTime"); }
};

class LoadUnloadRecordListDTO : public oatpp::DTO
{
    DTO_INIT(LoadUnloadRecordListDTO, DTO);
    DTO_FIELD(List<LoadUnloadRecordListItemDTO::Wrapper>, rows) =
        List<LoadUnloadRecordListItemDTO::Wrapper>::createShared();
    DTO_FIELD_INFO(rows) { info->description = ZH_WORDS_GETTER("waybill.field.recordList"); }
};

#include OATPP_CODEGEN_END(DTO)

#endif // WAYBILL_LOAD_UNLOAD_RECORD_LIST_ITEM_DTO_H
