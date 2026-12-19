#pragma once

#ifndef _DATA_SELECTION_NAME_DTO_
#define _DATA_SELECTION_NAME_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class DataSelectionNameDTO : public oatpp::DTO
{
	DTO_INIT(DataSelectionNameDTO, DTO);

	DTO_FIELD(String, id) = "1001";
	DTO_FIELD_INFO(id) {
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.id");
	}

	DTO_FIELD(String, name) = "";
	DTO_FIELD_INFO(name) {
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.name");
	}
	DTO_FIELD(String, telephone) = "";
	DTO_FIELD_INFO(telephone) {
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.telephone");
	}
};

class DataSelectionNamePageDTO
	: public PageDTO<DataSelectionNameDTO::Wrapper>
{
	DTO_INIT(
		DataSelectionNamePageDTO,
		PageDTO<DataSelectionNameDTO::Wrapper>
	);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DATA_SELECTION_NAME_DTO_