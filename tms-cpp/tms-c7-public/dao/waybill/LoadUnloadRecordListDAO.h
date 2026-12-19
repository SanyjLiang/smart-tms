#pragma once
#ifndef _LOAD_UNLOAD_RECORD_LIST_DAO_
#define _LOAD_UNLOAD_RECORD_LIST_DAO_

#include "BaseDAO.h"
#include "domain/do/selection/WaybillVoucherDO.h"
#include "domain/query/waybill/LoadUnloadRecordListQuery.h"


class LoadUnloadRecordListDAO : public BaseDAO
{
public:
	
	std::list<PtrWaybillVoucherDO> selectRecordList(const LoadUnloadRecordListQuery::Wrapper& query);
};

#endif 
