#pragma once

#ifndef TMS_C6_BANNER_VO_H
#define TMS_C6_BANNER_VO_H

#include "../../GlobalInclude.h"
#include "../../dto/cg/BannerDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class BannerListJsonVO : public JsonVO<BannerListDTO::Wrapper>
{
    DTO_INIT(BannerListJsonVO, JsonVO<BannerListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif
