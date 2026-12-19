#pragma once

#ifndef _OIL_CARD_DAO_
#define _OIL_CARD_DAO_

#include "BaseDAO.h"
#include "domain/do/selection/OilCardDO.h"
#include "domain/query/selection/OilCardNameQuery.h"


class OilCardDAO : public BaseDAO
{
public:
	
	std::list<PtrOilCardDO> selectByNameList(const OilCardNameQuery::Wrapper& query);
};

#endif 
