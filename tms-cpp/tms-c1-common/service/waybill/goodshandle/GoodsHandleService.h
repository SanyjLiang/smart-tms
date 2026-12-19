#pragma once
#include "domain/query/waybill/WaybillQuery.h"
#include "domain/dto/waybill/WaybillDTO.h"
#include "domain/vo/waybill/WaybillVO.h"

class HandleRecordListService
{
public:
	// Query the load / unload record list of one waybill
	GoodsHandleRecordListDTO::Wrapper getList(const GoodsHandleRecordListQuery::Wrapper& recordListQuery);
};

class HandleRecordDetailService
{
public:
	// Query one load / unload record detail
	GoodsHandleRecordDetailDTO::Wrapper getDetail(const GoodsHandleRecordDetailQuery::Wrapper& recordQuery);
};
