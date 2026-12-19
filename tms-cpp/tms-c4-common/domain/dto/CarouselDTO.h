#pragma once
#ifndef _CAROUSEL_DTO_H_
#define _CAROUSEL_DTO_H_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class CarouselDTO : public oatpp::DTO
{
    DTO_INIT(CarouselDTO, DTO);
    DTO_FIELD(UInt64, picId);
    DTO_FIELD(String, title);
    DTO_FIELD(String, imageUrl);
    DTO_FIELD(Int32, sequence);
};

class CarouselListDTO : public oatpp::DTO
{
    DTO_INIT(CarouselListDTO, DTO);
    DTO_FIELD(List<CarouselDTO::Wrapper>, rows);
};

#include OATPP_CODEGEN_END(DTO)
#endif
