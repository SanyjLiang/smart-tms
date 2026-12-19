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
#ifndef _DATA_SELECTION_MAPPER_ZONE_H_
#define _DATA_SELECTION_MAPPER_ZONE_H_
#include "Mapper.h"
#include "domain/do/dataSelection/DictValueDO.h"
#include "domain/do/dataSelection/AreaDO.h"
#include "domain/do/shipper/ShipperDO.h"

class ZoneDictionaryValueMapper : public Mapper<PtrDictValueDO> {
public:
    PtrDictValueDO mapper(ResultSet* resultSet) const override {
        auto row = std::make_shared<DictValueDO>();
        row->setDictValueId(resultSet->getInt64("dict_value_id"));
        row->setValueCode(resultSet->getString("value_code"));
        row->setValueName(resultSet->getString("value_name"));
        row->setSort(resultSet->getInt("sort"));
        return row;
    }
};

class ZoneAreaNameMapper : public Mapper<DataSelectionDAO_Zone::AreaSelection> {
public:
    DataSelectionDAO_Zone::AreaSelection mapper(ResultSet* resultSet) const override {
        auto row = std::make_shared<AreaDO>();
        row->setAreaCode(resultSet->getUInt("area_code"));
        row->setAreaName(resultSet->getString("area_name"));
        return { row, resultSet->getInt("sub_count") };
    }
};

class ZoneShipperNameMapper : public Mapper<PtrShipperDO> {
public:
    PtrShipperDO mapper(ResultSet* resultSet) const override {
        auto row = std::make_shared<ShipperDO>();
        row->setShipperId(resultSet->getInt64("shipper_id"));
        row->setConsignor(resultSet->getString("consignor"));
        return row;
    }
};

class ZoneSelectionCountMapper : public Mapper<uint64_t> {
public:
    uint64_t mapper(ResultSet* resultSet) const override {
        return resultSet->getUInt64(1);
    }
};
#endif
