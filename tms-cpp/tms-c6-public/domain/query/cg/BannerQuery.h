#pragma once

#ifndef TMS_C6_BANNER_QUERY_H
#define TMS_C6_BANNER_QUERY_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Carousel list query of the mobile home page.
 */
class BannerQuery : public oatpp::DTO
{
    DTO_INIT(BannerQuery, DTO);

    // Carousel type, 1 by default
    API_DTO_FIELD(Int32, type, ZH_WORDS_GETTER("home.field.carousel-type"), false, 1);
};

#include OATPP_CODEGEN_END(DTO)

#endif
