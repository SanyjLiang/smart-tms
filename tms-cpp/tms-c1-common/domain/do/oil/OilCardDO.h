#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zero-one
 @Date: 2025/11/20 11:20:00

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
#include "../DoInclude.h"

class OilCardDO : public BaseDO {
    MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
    MYSQL_SYNTHESIZE(string, oilCardNo, OilCardNo);
    MYSQL_SYNTHESIZE(string, brand, Brand);
    MYSQL_SYNTHESIZE(int, type, Type);
    MYSQL_SYNTHESIZE(int, fuelType, FuelType);
    MYSQL_SYNTHESIZE(double, balance, Balance);
    MYSQL_SYNTHESIZE(uint64_t, useDriverId, UseDriverId);
public:
    OilCardDO() : BaseDO("t_oil_card") {
        MYSQL_ADD_FIELD_PK("oil_card_id", "ull", oilCardId);
        MYSQL_ADD_FIELD("oil_card_no", "s", oilCardNo);
        MYSQL_ADD_FIELD("brand", "s", brand);
        MYSQL_ADD_FIELD("type", "i", type);
        MYSQL_ADD_FIELD("fuel_type", "i", fuelType);
        MYSQL_ADD_FIELD("balance", "d", balance);
        MYSQL_ADD_FIELD("use_driver_id", "ull", useDriverId);
    }
};

typedef std::shared_ptr<OilCardDO> PtrOilCardDO;
