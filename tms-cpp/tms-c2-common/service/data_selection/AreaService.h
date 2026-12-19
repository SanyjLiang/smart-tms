#ifndef _AREA_SERVICE_H_
#define _AREA_SERVICE_H_

#include "stdafx.h"
#include "domain/query/data_selection/DataSelectionQueries.h"
#include "domain/vo/AreaJsonVO.h"

/*
 * Child area service.
 * Serves only the area interface: /data-selection/area/query-all
 */
class AreaService
{
public:
    AreaJsonVO::Wrapper queryAreaChildren(const AreaQuery::Wrapper& query);
};

#endif
