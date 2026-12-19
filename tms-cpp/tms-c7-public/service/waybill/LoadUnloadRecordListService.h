#pragma once

#ifndef _LOAD_UNLOAD_RECORD_LIST_SERVICE_
#define _LOAD_UNLOAD_RECORD_LIST_SERVICE_

#include "domain/query/waybill/LoadUnloadRecordListQuery.h"
#include "domain/dto/waybill/LoadUnloadRecordListItemDTO.h"

class LoadUnloadRecordListService
{
public:
	LoadUnloadRecordListDTO::Wrapper queryLoadUnloadRecordList(const LoadUnloadRecordListQuery::Wrapper& query);
};

#endif 
