/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/23 23:40:29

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
#ifndef _SHIPPER_DO_H_
#define _SHIPPER_DO_H_

#include "stdafx.h"
#include "BaseDO.h"

using namespace std;

class ShipperDO : public BaseDO
{
public:
    MYSQL_SYNTHESIZE(uint64_t, shipperId, ShipperId);
    MYSQL_SYNTHESIZE(string, consignor, Consignor);
    MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);

    ShipperDO() : BaseDO("t_shipper")
    {
        MYSQL_ADD_FIELD("shipper_id", "ull", shipperId);
        MYSQL_ADD_FIELD("consignor", "s", consignor);
        MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
    }
};

typedef std::shared_ptr<ShipperDO> PtrShipperDO;

#endif
