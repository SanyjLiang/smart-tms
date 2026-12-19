#pragma once
#include "domain/query/waybill/WaybillQuery.h"
#include "domain/dto/waybill/WaybillDTO.h"
#include "domain/vo/waybill/WaybillVO.h"
class WaybillDetailService
{
public:
	//获取运单详情
	WaybillDTO::Wrapper getDetail(const WaybillQuery::Wrapper& waybillQuery);
	//WaybillJsonVO::Wrapper getDetail(const WaybillQuery::Wrapper& waybillQuery);

};