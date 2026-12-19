#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/11/18
*/
#ifndef _OWNER_NAME_VO_H_
#define _OWNER_NAME_VO_H_

#include "../../GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "../../dto/owner/OwnerNameDTO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

class OwnerNameJsonVO : public JsonVO<OwnerNameDTO::Wrapper>
{
    DTO_INIT(OwnerNameJsonVO, JsonVO<OwnerNameDTO::Wrapper>);
};

class OwnerNamePageJsonVO : public JsonVO<OwnerNamePageDTO::Wrapper>
{
    DTO_INIT(OwnerNamePageJsonVO, JsonVO<OwnerNamePageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_OWNER_NAME_VO_H_