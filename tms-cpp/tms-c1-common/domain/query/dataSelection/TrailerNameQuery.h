#pragma once
#ifndef _TRAILER_NAME_QUERY_
#define _TRAILER_NAME_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class TrailerNameQuery : public PageQuery
{
	DTO_INIT(TrailerNameQuery, PageQuery);

	DTO_FIELD(Int64, vehicleId);
	DTO_FIELD_INFO(vehicleId)
	{
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.vehicleId");
	}

	DTO_FIELD(String, bracketNo) = "";
	DTO_FIELD_INFO(bracketNo)
	{
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.bracketNo");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif
