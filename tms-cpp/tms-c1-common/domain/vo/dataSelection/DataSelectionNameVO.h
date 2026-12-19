#pragma once

#ifndef _DATA_SELECTION_NAME_VO_
#define _DATA_SELECTION_NAME_VO_

#include "../../GlobalInclude.h"
#include "../../dto/dataSelection/DataSelectionNameDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class DataSelectionNamePageJsonVO
	: public JsonVO<DataSelectionNamePageDTO::Wrapper>
{
	DTO_INIT(
		DataSelectionNamePageJsonVO,
		JsonVO<DataSelectionNamePageDTO::Wrapper>
	);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DATA_SELECTION_NAME_VO_