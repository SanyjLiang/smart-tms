#pragma once
#ifndef _CAROUSEL_SERVICE_
#define _CAROUSEL_SERVICE_

#include "domain/dto/CarouselDTO.h"

class CarouselService
{
public:
    oatpp::List<CarouselDTO::Wrapper> listAll(int type = 1);
};

#endif // !_CAROUSEL_SERVICE_
