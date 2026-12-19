#ifndef _SHIPPER_SERVICE_H_
#define _SHIPPER_SERVICE_H_

#include "stdafx.h"
#include "domain/query/data_selection/DataSelectionQueries.h"
#include "domain/vo/ShipperJsonVO.h"

/*
 * Shipper name list service.
 * Serves only the shipper interface: /data-selection/shipper/query-all
 * The enterprise ID is taken from the token payload by the controller.
 */
class ShipperService
{
public:
    ShipperJsonVO::Wrapper queryShipperPage(const ShipperQuery::Wrapper& query, uint64_t enterpriseId);
};

#endif
