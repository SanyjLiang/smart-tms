#pragma once
#ifndef _DRIVER_BANK_DTO_H_
#define _DRIVER_BANK_DTO_H_


#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 司机银行卡名称（C8 契约：只返回 bankId + bankName）
 */
class DriverBankDTO : public oatpp::DTO
{
	DTO_INIT(DriverBankDTO, DTO);
	// 银行卡ID
	DTO_FIELD(Int64, bankId);
	DTO_FIELD_INFO(bankId) {
		info->description = ZH_WORDS_GETTER("driver.bankId");
	}
	// 银行名称
	DTO_FIELD(String, bankName);
	DTO_FIELD_INFO(bankName) {
		info->description = ZH_WORDS_GETTER("driver.bankName");
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif