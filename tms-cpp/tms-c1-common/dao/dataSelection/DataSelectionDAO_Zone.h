#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
 @Date: 2026/11/26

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
#ifndef _DATA_SELECTION_DAO_ZONE_H_
#define _DATA_SELECTION_DAO_ZONE_H_
#include "BaseDAO.h"
#include "domain/do/dataSelection/DictValueDO.h"
#include "domain/do/dataSelection/AreaDO.h"
#include "domain/do/shipper/ShipperDO.h"
#include "domain/query/dataSelection/ShipperNameQuery.h"

class DataSelectionDAO_Zone : public BaseDAO {
private:
    std::string shipperCondition(const ShipperNameQuery::Wrapper& query,
        int64_t enterpriseId, int32_t approvedStatus, SqlParams& params);
public:
    std::list<PtrDictValueDO> selectDictionary(const std::string& dictKeyCode, const std::string& keyword);
    bool areaExists(uint32_t areaCode);
    struct AreaSelection { PtrAreaDO area; int32_t subCount; };
    std::list<AreaSelection> selectAreaChildren(uint32_t parentCode, const std::string& areaName);
    uint64_t countShippers(const ShipperNameQuery::Wrapper& query,
        int64_t enterpriseId, int32_t approvedStatus);
    std::list<PtrShipperDO> selectShippers(const ShipperNameQuery::Wrapper& query,
        int64_t enterpriseId, int32_t approvedStatus, uint64_t offset);
};
#endif
