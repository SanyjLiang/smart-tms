#pragma once
#ifndef _LOAD_UNLOAD_DETAIL_DAO_
#define _LOAD_UNLOAD_DETAIL_DAO_

#include "BaseDAO.h"
#include "domain/do/selection/WaybillVoucherDO.h"
#include "domain/query/waybill/LoadUnloadDetailQuery.h"

class LoadUnloadDetailDAO : public BaseDAO
{
public:
	PtrWaybillVoucherDO selectByVoucherId(const LoadUnloadDetailQuery::Wrapper& query);
};

#endif 