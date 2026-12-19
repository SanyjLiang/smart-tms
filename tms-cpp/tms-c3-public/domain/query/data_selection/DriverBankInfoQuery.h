#pragma once

#ifndef _DRIVERBANKINFO_QUERY_
#define _DRIVERBANKINFO_QUERY_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class DriverBankInfoQuery : public oatpp::DTO {			// 不分页正常用就是，分页的话需要继承 pageQuery
	DTO_INIT(DriverBankInfoQuery, oatpp::DTO);

	DTO_FIELD(UInt64, driverId);
	DTO_FIELD_INFO(driverId) {
		info->required = true;
		info->description = ZH_WORDS_GETTER("data_selection.field.driverId");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVERBANKINFO_QUERY_