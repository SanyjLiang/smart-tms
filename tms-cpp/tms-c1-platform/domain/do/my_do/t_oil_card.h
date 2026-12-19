#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: [Author Name]
 @Date: [YYYY/MM/DD HH:MM:SS]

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
#ifndef _OILCARDDO_H_
#define _OILCARDDO_H_

#include "../DoInclude.h"

class OilCardDO : public BaseDO {
    // 油卡ID
    MYSQL_SYNTHESIZE(std::string, oilCardId, OilCardId);
    // 油卡号
    MYSQL_SYNTHESIZE(std::string, oilCardNo, OilCardNo);
    // 品牌
    MYSQL_SYNTHESIZE(std::string, brand, Brand);
    // 卡类型
    MYSQL_SYNTHESIZE(int, type, Type);
    // 燃油类型
    MYSQL_SYNTHESIZE(int, fuelType, FuelType);
    // 余额
    MYSQL_SYNTHESIZE(double, balance, Balance);
    // 使用人ID
    MYSQL_SYNTHESIZE(std::string, useDriverId, UseDriverId);

public:
    OilCardDO() : BaseDO("t_oil_card") {
        MYSQL_ADD_FIELD_PK("oil_card_id", "s", oilCardId);
        MYSQL_ADD_FIELD("oil_card_no", "s", oilCardNo);
        MYSQL_ADD_FIELD("brand", "s", brand);
        MYSQL_ADD_FIELD("type", "i", type);
        MYSQL_ADD_FIELD("fuel_type", "i", fuelType);
        MYSQL_ADD_FIELD("balance", "d", balance);
        MYSQL_ADD_FIELD("use_driver_id", "s", useDriverId);
    }
};

typedef std::shared_ptr<OilCardDO> PtrOilCardDO;

#endif // !_OILCARDDO_H_
