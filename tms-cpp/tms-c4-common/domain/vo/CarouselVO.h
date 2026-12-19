#pragma once
#ifndef _CAROUSEL_VO_H_
#define _CAROUSEL_VO_H_

#include "domain/GlobalInclude.h"
#include "domain/dto/CarouselDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class CarouselListJsonVO : public JsonVO<CarouselListDTO::Wrapper>
{
    DTO_INIT(CarouselListJsonVO, JsonVO<CarouselListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CAROUSEL_VO_H_
