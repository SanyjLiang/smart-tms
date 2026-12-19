#pragma once

#ifndef _LOAD_UNLOAD_DETAIL_SERVICE_
#define _LOAD_UNLOAD_DETAIL_SERVICE_

#include "domain/query/waybill/LoadUnloadDetailQuery.h"
#include "domain/dto/waybill/LoadUnloadDetailDTO.h"

class LoadUnloadDetailService
{
public:
	
	LoadUnloadDetailDTO::Wrapper queryLoadUnloadDetail(const LoadUnloadDetailQuery::Wrapper& query);
};

#endif 
