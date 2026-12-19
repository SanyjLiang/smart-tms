#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/11/18
*/
#ifndef _DRIVER_NAME_DTO_H_
#define _DRIVER_NAME_DTO_H_

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

class DriverNameDTO : public oatpp::DTO
{
    DTO_INIT(DriverNameDTO, DTO);

    DTO_FIELD(UInt64, driverId);
    DTO_FIELD(String, driverName);
    DTO_FIELD(String, telephone);
};

class DriverNamePageDTO : public PageDTO<DriverNameDTO::Wrapper>
{
    DTO_INIT(DriverNamePageDTO, PageDTO<DriverNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_NAME_DTO_H_
