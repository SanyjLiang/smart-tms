#pragma once
#ifndef _DRIVER_BANK_QUERY_
#define _DRIVER_BANK_QUERY_
#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class DriverBankQuery : public oatpp::DTO
{
	DTO_INIT(DriverBankQuery, DTO);

	DTO_FIELD(Int64, driverId);
	DTO_FIELD_INFO(driverId) {
		info->required = true;
		info->description = ZH_WORDS_GETTER("driver.id");
	}
public:
	std::string validata()
	{
		// 先判空再取值，空包装器直接比大小会崩
		if (!driverId || driverId.getValue(0) <= 0)
			return "driverId invalidate";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_BANK_QUERY_