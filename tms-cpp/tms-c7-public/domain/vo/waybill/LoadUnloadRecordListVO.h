#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: yeyushengfan
 @Date: 2026/11/20

 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_LOAD_UNLOAD_RECORD_LIST_VO_H
#define WAYBILL_LOAD_UNLOAD_RECORD_LIST_VO_H

#include "../../dto/waybill/LoadUnloadRecordListItemDTO.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class LoadUnloadRecordListJsonVO : public JsonVO<LoadUnloadRecordListDTO::Wrapper>
{
    DTO_INIT(LoadUnloadRecordListJsonVO, JsonVO<LoadUnloadRecordListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // WAYBILL_LOAD_UNLOAD_RECORD_LIST_VO_H
