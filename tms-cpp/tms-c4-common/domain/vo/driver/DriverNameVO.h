#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/11/18
*/
#ifndef _DRIVER_NAME_VO_H_
#define _DRIVER_NAME_VO_H_

#include "../../GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "../../dto/driver/DriverNameDTO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

class DriverNameJsonVO : public JsonVO<DriverNameDTO::Wrapper>
{
    DTO_INIT(DriverNameJsonVO, JsonVO<DriverNameDTO::Wrapper>);
};

class DriverNamePageJsonVO : public JsonVO<DriverNamePageDTO::Wrapper>
{
    DTO_INIT(DriverNamePageJsonVO, JsonVO<DriverNamePageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_NAME_VO_H_
