#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/12/01

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef _OWNER_DAO_H_
#define _OWNER_DAO_H_

#include "BaseDAO.h"
#include "domain/do/owner/ShipperDO.h"
#include "domain/query/owner/OwnerQuery.h"

/**
 * Data access object of the shipper table (the owner of the goods).
 * Only the query logic of this module is extended here, the write operations come from BaseDAO.
 */
class OwnerDAO : public BaseDAO
{
private:
    /**
     * Build the filter clause that is shared by the count and the page query.
     * The filter parameters are appended to params in the same order as the placeholders.
     * @param query query object that carries the filter conditions
     * @param params parameter container, filled by this method
     * @return the SQL fragment that starts with " WHERE "
     */
    std::string queryConditionBuilder(const OwnerQuery::Wrapper& query, SqlParams& params);

public:
    /**
     * Count the owners that match the filter conditions of the query object.
     * @param query query object that carries the filter conditions
     * @return the total number of matched rows
     */
    uint64_t countByName(const OwnerQuery::Wrapper& query);

    /**
     * Query one page of the owners that match the filter conditions of the query object.
     * @param query query object that carries the filter conditions
     * @param offset number of rows that have to be skipped
     * @param pageSize maximum number of rows of this page
     * @return the owners of the requested page
     */
    std::list<PtrShipperDO> selectPageByName(const OwnerQuery::Wrapper& query,
        uint64_t offset, uint64_t pageSize);
};

#endif // !_OWNER_DAO_H_
