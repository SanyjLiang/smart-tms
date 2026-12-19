/*
 Copyright Zero One Star. All rights reserved.

 @Author: PiPi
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
#ifndef _WAYBILL_DAO_H_
#define _WAYBILL_DAO_H_
#include <cstdint>
#include "BaseDAO.h"
#include <list>
#include <string>
#include "domain/do/common/waybill/WaybillDO.h"
#include "domain/query/driver/waybill/DriverWaybillQuery.h"

class WaybillDAO : public BaseDAO
{
public:
    // Joined projection used by the driver waybill page. It is not a DO.
    struct DriverWaybillRow
    {
        int64_t waybillId = 0;
        std::string waybillNumber;
        int waybillStatus = 0;
        std::string shipperName;
        std::string driverName;
        std::string driverPhone;
        std::string vehicleNumber;
        std::string loadAddress;
        std::string unloadAddress;
        int expenseStatus = 0;
        std::string createTime;
    };
    PtrWaybillDO queryById(int64_t waybillId, int64_t enterpriseId);
    uint64_t countByDriver(const DriverWaybillQuery::Wrapper& query, int64_t driverId, int64_t enterpriseId);
    std::list<DriverWaybillRow> selectByDriver(const DriverWaybillQuery::Wrapper& query, int64_t driverId, int64_t enterpriseId);
    int updateStatus(int64_t waybillId, int64_t driverId, int64_t enterpriseId, int fromStatus, int toStatus);
    int completeWaybill(int64_t waybillId, int64_t driverId, int64_t enterpriseId, const std::string& receiveGoodsTime);
    int updateLeadSealNumber(int64_t waybillId, int64_t enterpriseId, const std::string& leadSealNumber);
    int updateVoucherTime(int64_t waybillId, int64_t enterpriseId, int type, const std::string& timestamp);
};

#endif // !_WAYBILL_DAO_H_
