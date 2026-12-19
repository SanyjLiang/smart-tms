#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: yeyushengfan
 @Date: 2026/11/20

 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_DETAIL_VO_H
#define WAYBILL_DETAIL_VO_H

#include "../../dto/waybill/WaybillDetailDTO.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class WaybillDetailJsonVO : public JsonVO<WaybillDetailDTO::Wrapper>
{
    DTO_INIT(WaybillDetailJsonVO, JsonVO<WaybillDetailDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // WAYBILL_DETAIL_VO_H
