#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: white1
 @Date: 2026/11/27 22:00:00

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
#ifndef _SHIPPERDAO_H_
#define _SHIPPERDAO_H_

#include <list>
#include <vector>

#include "BaseDAO.h"
#include "domain/do/shipper/ShipperDO.h"

class ShipperDAO : public BaseDAO {
public:
    // Query one shipper, used by the order detail
    PtrShipperDO selectById(int64_t shipperId, int64_t enterpriseId);
    // Query a batch of shippers, used by the order list
    std::list<PtrShipperDO> selectByIds(const std::vector<int64_t>& shipperIds, int64_t enterpriseId);
};

#endif // !_SHIPPERDAO_H_
