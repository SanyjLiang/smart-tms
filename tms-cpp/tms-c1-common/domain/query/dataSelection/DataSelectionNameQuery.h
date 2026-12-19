#pragma once

#ifndef _DATA_SELECTION_NAME_QUERY_
#define _DATA_SELECTION_NAME_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class DataSelectionNameQuery : public PageQuery
{
	DTO_INIT(DataSelectionNameQuery, PageQuery);

	DTO_FIELD(String, keyword) = "";
	DTO_FIELD_INFO(keyword) {
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.keyword");
	}

	DTO_FIELD(Int32, status) = 1;
	DTO_FIELD_INFO(status) {
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.status");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DATA_SELECTION_NAME_QUERY_