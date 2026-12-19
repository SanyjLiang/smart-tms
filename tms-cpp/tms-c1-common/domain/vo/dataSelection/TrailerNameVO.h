#pragma once
#ifndef _TRAILER_NAME_VO_
#define _TRAILER_NAME_VO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class TrailerNameDTO : public oatpp::DTO
{
	DTO_INIT(TrailerNameDTO, DTO);

	DTO_FIELD(Int64, bracketId);
	DTO_FIELD_INFO(bracketId)
	{
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.bracketId");
	}

	DTO_FIELD(String, bracketNo);
	DTO_FIELD_INFO(bracketNo)
	{
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.bracketNo");
	}

	DTO_FIELD(String, bracketType);
	DTO_FIELD_INFO(bracketType)
	{
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.bracketType");
	}
};

class TrailerNamePageDTO
	: public PageDTO<TrailerNameDTO::Wrapper>
{
	DTO_INIT(
		TrailerNamePageDTO,
		PageDTO<TrailerNameDTO::Wrapper>
	);
};

class TrailerNamePageJsonVO
	: public JsonVO<TrailerNamePageDTO::Wrapper>
{
	DTO_INIT(
		TrailerNamePageJsonVO,
		JsonVO<TrailerNamePageDTO::Wrapper>
	);
};

#include OATPP_CODEGEN_END(DTO)

#endif
