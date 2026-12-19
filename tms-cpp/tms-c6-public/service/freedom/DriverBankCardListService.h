#pragma once

#ifndef _DRIVER_BANK_CARD_LIST_SERVICE_
#define _DRIVER_BANK_CARD_LIST_SERVICE_

#include "../../domain/dto/freedom/DriverBankCardListDTO.h"

/**
 * 管理端司机银行卡业务逻辑层
 */
class DriverBankCardListService
{
public:
	/**
	 * 查询银行卡列表
	 *
	 * @param driverId 司机ID；为空时查询全部
	 * @return 银行卡列表 DTO
	 */
	oatpp::List<DriverBankCardListDTO::Wrapper> listByDriverId(
		const std::string& driverId
	);
};

#endif // !_DRIVER_BANK_CARD_LIST_SERVICE_
