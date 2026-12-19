#pragma once
#ifndef _DATA_SELECTION_DRIVER_VO_
#define _DATA_SELECTION_DRIVER_VO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class DriverVO : public oatpp::DTO
{
	DTO_INIT(DriverVO, DTO);

	DTO_FIELD(Int64, driverId);
	DTO_FIELD_INFO(driverId)
	{
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.driverId");
	}

	DTO_FIELD(String, driverName);
	DTO_FIELD_INFO(driverName)
	{
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.driverName");
	}

	DTO_FIELD(String, telephone);
	DTO_FIELD_INFO(telephone)
	{
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.telephone");
	}
};

class DriverPageVO : public PageDTO<DriverVO::Wrapper>
{
	DTO_INIT(DriverPageVO, PageDTO<DriverVO::Wrapper>);
};

class DriverJsonVO : public JsonVO<DriverPageVO::Wrapper>
{
	DTO_INIT(DriverJsonVO, JsonVO<DriverPageVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif
