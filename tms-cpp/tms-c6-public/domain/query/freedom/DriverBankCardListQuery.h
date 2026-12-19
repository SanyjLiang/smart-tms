#pragma once

#ifndef _DRIVER_BANK_CARD_LIST_QUERY_
#define _DRIVER_BANK_CARD_LIST_QUERY_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 司机银行卡列表 - 查询条件
 *
 * 司机ID取自登录 Token，不再作为请求参数，因此这里不声明任何字段。
 * 保留空 DTO 是为了 API_DEF_ENDPOINT_INFO_QUERY_AUTH 的 Swagger 声明。
 */
class DriverBankCardListQuery : public oatpp::DTO
{
	DTO_INIT(DriverBankCardListQuery, DTO);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_BANK_CARD_LIST_QUERY_