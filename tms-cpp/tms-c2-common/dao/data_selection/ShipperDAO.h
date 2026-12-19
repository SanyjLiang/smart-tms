#ifndef _SHIPPER_DAO_H_
#define _SHIPPER_DAO_H_

#include "stdafx.h"
#include "BaseDAO.h"
#include "domain/do/data_selection/ShipperDO.h"
#include "domain/query/data_selection/DataSelectionQueries.h"

class ShipperDAO : public BaseDAO
{
public:
    uint64_t count(const ShipperQuery::Wrapper& query, uint64_t enterpriseId);
    std::list<PtrShipperDO> selectAll(const ShipperQuery::Wrapper& query, uint64_t enterpriseId);
};

#endif
