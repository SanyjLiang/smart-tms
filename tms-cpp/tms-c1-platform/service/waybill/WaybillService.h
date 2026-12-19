#pragma once
#ifndef _WAYBILL_SERVICE_
#define _WAYBILL_SERVICE_


#include "domain/vo/waybill/WaybillPageVO.h"
#include "domain/query/waybill/WaybillListQuery.h"
#include "domain/dto/waybill/CompleteWaybillDTO.h"
#include "domain/vo/waybill/CompleteWaybillVO.h"
#include <cstdint>
#include <string>

class WaybillService
{
public:
	// 运单列表（条件 + 分页）
	WaybillPageDTO::Wrapper listAll(const WaybillListQuery::Wrapper& query, int64_t enterpriseId);
	// 获取运费；不存在/已作废返回 nullptr
	
	CompleteWaybillVO::Wrapper completeWaybill(const CompleteWaybillDTO::Wrapper& dto,
		int64_t enterpriseId, std::string& message);
	
};

#endif // !_WAYBILL_SERVICE_
