#pragma once
#ifndef _CAROUSEL_CONTROLLER_H_
#define _CAROUSEL_CONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/CarouselVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("home.tags")

class CarouselController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(CarouselController);

public:
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("home.pic.query-list.summary"),
        queryCarouselList,
        CarouselListJsonVO::Wrapper,
        API_TAG,
        info->queryParams["type"].description = ZH_WORDS_GETTER("home.pic.type");
        info->queryParams["type"].required = false;
    );

    API_HANDLER_ENDPOINT_AUTH(
        API_M_GET,
        "/app/common/home/query-all",
        queryCarouselList,
        QUERY(Int32, type, "type", 1),
        executeQueryCarouselList(type)
    );

private:
    CarouselListJsonVO::Wrapper executeQueryCarouselList(
        const Int32& type
    );
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_CAROUSEL_CONTROLLER_H_
