#pragma once

#ifndef _DRIVER_BANK_CARD_LIST_VO_
#define _DRIVER_BANK_CARD_LIST_VO_

#include "../../GlobalInclude.h"
#include "../../dto/freedom/DriverBankCardListDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 获取司机绑定的银行卡 - 列表响应
 */
class DriverBankCardListVO
	: public JsonVO<oatpp::List<DriverBankCardListDTO::Wrapper>>
{
	//VO继承JSONVO
	DTO_INIT(
		DriverBankCardListVO,
		JsonVO<oatpp::List<DriverBankCardListDTO::Wrapper>>
	);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_BANK_CARD_LIST_VO_
