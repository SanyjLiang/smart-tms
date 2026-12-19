/*
 Copyright Zero One Star. All rights reserved.

 @Author: Youmingbigan
 @Date: 2026/11/28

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
#ifndef _ORDER_DAO_H_
#define _ORDER_DAO_H_
#include <cstdint>
#include "BaseDAO.h"
#include <memory>
#include <string>
#include "domain/do/common/waybill/OrderDO.h"

class OrderDAO : public BaseDAO
{
public:
    // Joined fields used by the public waybill detail endpoint.
    struct WaybillDetailRow
    {
        uint64_t waybillId = 0;
        std::string waybillNumber;
        int waybillStatus = 0;
        std::string routeName;
        std::string leadSealNumber;
        uint64_t driverId = 0;
        std::string driverName;
        std::string vehicleNumber;
    };

    std::shared_ptr<WaybillDetailRow> queryWaybillDetail(uint64_t waybillId, int64_t enterpriseId);
    PtrOrderDO queryById(int64_t orderId, int64_t enterpriseId);
    PtrOrderDO queryByOrderNo(const std::string& orderNo, int64_t enterpriseId);
};

#endif // !_ORDER_DAO_H_
