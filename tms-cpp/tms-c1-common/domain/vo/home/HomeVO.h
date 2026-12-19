/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/19

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/

#pragma once
#ifndef _HOME_VO_
#define _HOME_VO_
#include "../../GlobalInclude.h"
#include "../../dto/home/BannerDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Home banner list JsonVO: {code,message,data:{rows:[...]}}
 */
class BannerListJsonVO : public JsonVO<BannerListDTO::Wrapper>
{
	DTO_INIT(BannerListJsonVO, JsonVO<BannerListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_HOME_VO_
