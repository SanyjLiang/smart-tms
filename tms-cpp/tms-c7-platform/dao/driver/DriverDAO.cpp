/*
 Copyright Zero One Star. All rights reserved.

 @Author: wude
 @Date: 2026/11/29 19:00:00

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
#include "stdafx.h"
#include "DriverDAO.h"
#include "DriverMapper.h"

PtrDriverDO DriverDAO::selectById(int64_t driverId)
{
    string sql =
        "SELECT driver_id, enterprise_id, driver_name, telephone, business_mode, "
        "shorthand_code, vehicle_class, manager_id, remark, status, audit_status, "
        "audit_remark, deleted_flag, create_user_id, update_user_id, "
        "create_time, update_time "
        "FROM t_driver "
        "WHERE driver_id = ? AND deleted_flag = 0";

    return sqlSession->executeQueryOne<PtrDriverDO>(sql , DriverMapper() , "%ll" , driverId);
}

uint64_t DriverDAO::countByPhone(int64_t enterpriseId ,
    const std::string& telephone ,
    int64_t excludeDriverId)
{
    string sql =
        "SELECT COUNT(*) FROM t_driver "
        "WHERE enterprise_id = ? AND telephone = ? "
        "AND deleted_flag = 0 AND driver_id <> ?";

    SqlParams params;
    SQLPARAMS_PUSH(params , "ll" , int64_t , enterpriseId);
    SQLPARAMS_PUSH(params , "s" , std::string , telephone);
    SQLPARAMS_PUSH(params , "ll" , int64_t , excludeDriverId);

    return sqlSession->executeQueryNumerical(sql , params);
}

uint64_t DriverDAO::countActiveWaybills(int64_t driverId , int64_t enterpriseId)
{
    // waybill_status 50 means cancelled; any other status blocks deletion.
    string sql =
        "SELECT COUNT(*) FROM t_waybill "
        "WHERE driver_id = ? AND enterprise_id = ? AND waybill_status <> 50";

    SqlParams params;
    SQLPARAMS_PUSH(params , "ll" , int64_t , driverId);
    SQLPARAMS_PUSH(params , "ll" , int64_t , enterpriseId);

    return sqlSession->executeQueryNumerical(sql , params);
}