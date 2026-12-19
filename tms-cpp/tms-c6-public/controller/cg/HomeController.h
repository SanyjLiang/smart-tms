#pragma once

#ifndef TMS_C6_HOME_CONTROLLER_H
#define TMS_C6_HOME_CONTROLLER_H

#include "domain/query/cg/BannerQuery.h"
#include "domain/vo/cg/BannerVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("home.tag")

class HomeController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(HomeController);

public:
    // Carousel list of the mobile home page, filtered by the carousel type (1 by default)
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(
        ZH_WORDS_GETTER("home.query-all.summary"), queryAllBanners, BannerQuery,
        BannerListJsonVO::Wrapper, API_TAG
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET, "/app/common/home/query-all", queryAllBanners, BannerQuery,
        execQueryAllBanners(query)
    );

private:
    BannerListJsonVO::Wrapper execQueryAllBanners(const BannerQuery::Wrapper& query);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif
