#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: yeyushengfan
 @Date: 2026/11/20

 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_LOAD_UNLOAD_DETAIL_VO_H
#define WAYBILL_LOAD_UNLOAD_DETAIL_VO_H

#include "../../dto/waybill/LoadUnloadDetailDTO.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class LoadUnloadDetailJsonVO : public JsonVO<LoadUnloadDetailDTO::Wrapper>
{
    DTO_INIT(LoadUnloadDetailJsonVO, JsonVO<LoadUnloadDetailDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // WAYBILL_LOAD_UNLOAD_DETAIL_VO_H
