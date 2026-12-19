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
#ifndef _BANNER_DTO_
#define _BANNER_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Home banner item (c8 contract).
 * Table: t_pic
 */
class BannerDTO : public oatpp::DTO
{
	DTO_INIT(BannerDTO, DTO);
	API_DTO_FIELD_DEFAULT(UInt64, picId, ZH_WORDS_GETTER("home.banner.field.picId"));
	API_DTO_FIELD_DEFAULT(String, title, ZH_WORDS_GETTER("home.banner.field.title"));
	API_DTO_FIELD_DEFAULT(String, imageUrl, ZH_WORDS_GETTER("home.banner.field.imageUrl"));
	API_DTO_FIELD_DEFAULT(Int32, sequence, ZH_WORDS_GETTER("home.banner.field.sequence"));

	BannerDTO()
	{
		picId = v_uint64(0);
		title = "";
		imageUrl = "";
		sequence = v_int32(0);
	}
};

/**
 * c8 response body: data.rows
 */
class BannerListDTO : public oatpp::DTO
{
	DTO_INIT(BannerListDTO, DTO);
	API_DTO_FIELD_DEFAULT(List<BannerDTO::Wrapper>, rows, ZH_WORDS_GETTER("home.banner.field.rows"));

	BannerListDTO()
	{
		rows = oatpp::List<BannerDTO::Wrapper>::createShared();
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_BANNER_DTO_
