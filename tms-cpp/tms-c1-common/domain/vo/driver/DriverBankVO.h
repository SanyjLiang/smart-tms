#pragma once
#ifndef _DRIVER_BANK_VO_H_
#define _DRIVER_BANK_VO_H_
#include "../../GlobalInclude.h"
#include "../../dto/driver/DriverBankDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)


class DriverBankJsonVO : public JsonVO<oatpp::List<DriverBankDTO::Wrapper>>
{
	DTO_INIT(DriverBankJsonVO, JsonVO<List<DriverBankDTO::Wrapper>>);
public:
	
	DriverBankJsonVO() {
		this->data = {};
	}
	void addData(const DriverBankDTO::Wrapper& dto) { this->data->push_back(dto); }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_BANK_VO_H_