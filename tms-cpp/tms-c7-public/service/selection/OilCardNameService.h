#pragma once

#ifndef _OIL_CARD_NAME_SERVICE_
#define _OIL_CARD_NAME_SERVICE_

#include "domain/query/selection/OilCardNameQuery.h"
#include "domain/dto/selection/OilCardNameDTO.h"

class OilCardNameService
{
public:
	oatpp::List<OilCardNameDTO::Wrapper> queryOilCardNames(const OilCardNameQuery::Wrapper& query);
};

#endif 
