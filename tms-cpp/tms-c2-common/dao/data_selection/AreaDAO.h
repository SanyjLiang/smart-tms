#ifndef _AREA_DAO_H_
#define _AREA_DAO_H_

#include "stdafx.h"
#include "BaseDAO.h"
#include "domain/do/data_selection/AreaDO.h"
#include "domain/query/data_selection/DataSelectionQueries.h"

class AreaDAO : public BaseDAO
{
public:
    std::list<PtrAreaDO> selectByParentCode(const AreaQuery::Wrapper& query);
};

#endif
