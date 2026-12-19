#include "stdafx.h"
#include "CarouselController.h"
#include "service/shiyue/CarouselService.h"

CarouselListJsonVO::Wrapper CarouselController::executeQueryCarouselList(
    const Int32& type)
{
    auto result = CarouselListJsonVO::createShared();
    if (type.getValue(1) <= 0) {
        result->init(nullptr, RS_PARAMS_INVALID);
        return result;
    }
    auto data = CarouselListDTO::createShared();
    data->rows = CarouselService().listAll(type.getValue(1));
    result->success(data);
    return result;
}
