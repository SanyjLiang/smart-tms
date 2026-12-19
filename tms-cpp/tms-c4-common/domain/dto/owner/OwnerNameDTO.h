#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/11/18
*/
#ifndef _OWNER_NAME_DTO_H_
#define _OWNER_NAME_DTO_H_

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

class OwnerNameDTO : public oatpp::DTO
{
    DTO_INIT(OwnerNameDTO, DTO);

    DTO_FIELD(UInt64, shipperId);
    DTO_FIELD(String, consignor);
};

class OwnerNamePageDTO : public PageDTO<OwnerNameDTO::Wrapper>
{
    DTO_INIT(OwnerNamePageDTO, PageDTO<OwnerNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_OWNER_NAME_DTO_H_
