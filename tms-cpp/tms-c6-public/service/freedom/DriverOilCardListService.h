#pragma once

#ifndef _DRIVER_OIL_CARD_LIST_SERVICE_
#define _DRIVER_OIL_CARD_LIST_SERVICE_

#include "../../domain/dto/freedom/DriverOilCardListDTO.h"

/**
 * 司机油卡业务逻辑层
 */
class DriverOilCardListService
{
public:
	/**
	 * 查询指定司机绑定的可用油卡
	 *
	 * @param driverId 当前登录司机ID
	 * @return 油卡列表 DTO
	 */
	oatpp::List<DriverOilCardListDTO::Wrapper> listByDriverId(
		const std::string& driverId
	);
};

#endif // !_DRIVER_OIL_CARD_LIST_SERVICE_
