#pragma once

#ifndef _DRIVER_OIL_CARD_LIST_VO_
#define _DRIVER_OIL_CARD_LIST_VO_

#include "../../GlobalInclude.h"
#include "../../dto/freedom/DriverOilCardListDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 获取司机绑定的油卡 - 列表响应
 */
class DriverOilCardListVO
	: public JsonVO<oatpp::List<DriverOilCardListDTO::Wrapper>>
{
	//VO继承JSONVO
	DTO_INIT(
		DriverOilCardListVO,
		JsonVO<oatpp::List<DriverOilCardListDTO::Wrapper>>
	);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_OIL_CARD_LIST_VO_
