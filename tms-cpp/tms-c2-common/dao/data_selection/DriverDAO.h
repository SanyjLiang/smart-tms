#ifndef _DRIVER_DAO_H_
#define _DRIVER_DAO_H_

#include "stdafx.h"
#include "BaseDAO.h"
#include "domain/do/data_selection/DriverDO.h"
#include "domain/query/data_selection/DataSelectionQueries.h"

class DriverDAO : public BaseDAO
{
public:
    uint64_t count(const DriverQuery::Wrapper& query, uint64_t enterpriseId);
    std::list<PtrDriverDO> selectAll(const DriverQuery::Wrapper& query, uint64_t enterpriseId);
};

#endif
