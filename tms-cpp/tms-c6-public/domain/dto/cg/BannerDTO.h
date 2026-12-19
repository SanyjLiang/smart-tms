#pragma once

#ifndef TMS_C6_BANNER_DTO_H
#define TMS_C6_BANNER_DTO_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * One carousel item of the mobile home page.
 */
class BannerDTO : public oatpp::DTO
{
    DTO_INIT(BannerDTO, DTO);

    API_DTO_FIELD_REQUIRE(UInt64, picId, ZH_WORDS_GETTER("home.field.picId"), true);
    API_DTO_FIELD_REQUIRE(String, title, ZH_WORDS_GETTER("home.field.title"), true);
    API_DTO_FIELD_REQUIRE(String, imageUrl, ZH_WORDS_GETTER("home.field.imageUrl"), true);
    API_DTO_FIELD_REQUIRE(Int32, sequence, ZH_WORDS_GETTER("home.field.sequence"), true);
};

/**
 * Carousel list payload: the rows are wrapped into an object so that the
 * response shape matches the C8 deployment of the same service.
 */
class BannerListDTO : public oatpp::DTO
{
    DTO_INIT(BannerListDTO, DTO);

    DTO_FIELD(List<BannerDTO::Wrapper>, rows) = List<BannerDTO::Wrapper>::createShared();
    DTO_FIELD_INFO(rows) { info->description = ZH_WORDS_GETTER("home.field.carouselList"); }
};

#include OATPP_CODEGEN_END(DTO)

#endif
