#pragma once

#ifndef DRIVERBANKCARDLISTDTO
#define DRIVERBANKCARDLISTDTO
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 司机银行卡列表
 */
class DriverBankCardListDTO : public oatpp::DTO
{
	DTO_INIT(DriverBankCardListDTO, DTO);

	// 银行卡ID，雪花算法ID为19位，超过 JS 安全整数范围，用字符串返回避免前端丢精度
	API_DTO_FIELD(
		String,
		bank_id,
		ZH_WORDS_GETTER("DRIVERBANKCARDLIST.field.id"),
		false,
		""
	);

	// 银行卡号
	API_DTO_FIELD(
		String,
		bank_account,
		ZH_WORDS_GETTER("DRIVERBANKCARDLIST.field.bank_account"),
		false,
		""
	);

	// 户主姓名
	API_DTO_FIELD(
		String,
		driver_name,
		ZH_WORDS_GETTER("DRIVERBANKCARDLIST.field.driver_name"),
		false,
		""
	);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_BANK_CARD_LIST_DTO_