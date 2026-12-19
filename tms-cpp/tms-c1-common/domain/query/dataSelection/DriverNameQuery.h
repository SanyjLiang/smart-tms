#pragma once
#ifndef _DRIVER_NAME_QUERY_
#define _DRIVER_NAME_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class DriverNameQuery : public PageQuery
{
	DTO_INIT(DriverNameQuery, PageQuery);

	DTO_FIELD(String, telephone) = "";
	DTO_FIELD_INFO(telephone)
	{
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.telephone");
	}

	DTO_FIELD(String, driverName) = "";
	DTO_FIELD_INFO(driverName)
	{
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.driverName");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif
