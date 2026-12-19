#pragma once

#ifndef _DRIVER_OIL_CARD_LIST_QUERY_
#define _DRIVER_OIL_CARD_LIST_QUERY_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 获取指定司机绑定的油卡 - 查询条件
 */
class DriverOilCardListQuery : public oatpp::DTO
{
	DTO_INIT(DriverOilCardListQuery, DTO);

	// 查询关键字，按油卡号
	//新建一个DTO防止数据污染
	// 登录就已确定，不由前端传查询
	//API_DTO_FIELD_DEFAULT(String, keywords, ZH_WORDS_GETTER("driver.oilcard.query.keywords"));

};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_OIL_CARD_LIST_QUERY_
