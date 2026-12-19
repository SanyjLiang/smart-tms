#pragma once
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
#ifndef _DRIVER_MAPPER_
#define _DRIVER_MAPPER_

#include "Mapper.h"
#include "../../domain/do/driver/DriverDO.h"

class DriverMapper : public Mapper<PtrDriverDO>
{
public:
    PtrDriverDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<DriverDO>();
        data->setDriverId(resultSet->getInt64("driver_id"));
        data->setEnterpriseId(resultSet->getInt64("enterprise_id"));
        data->setDriverName(resultSet->getString("driver_name"));
        data->setTelephone(resultSet->getString("telephone"));
        data->setBusinessMode(resultSet->getInt("business_mode"));
        data->setShorthandCode(resultSet->getString("shorthand_code"));
        data->setVehicleClass(resultSet->getString("vehicle_class"));
        data->setManagerId(resultSet->getInt64("manager_id"));
        data->setRemark(resultSet->getString("remark"));
        data->setStatus(resultSet->getInt("status"));
        data->setAuditStatus(resultSet->getInt("audit_status"));
        data->setAuditRemark(resultSet->getString("audit_remark"));
        data->setDeletedFlag(resultSet->getInt("deleted_flag"));
        data->setCreateUserId(resultSet->getInt64("create_user_id"));
        data->setUpdateUserId(resultSet->getInt64("update_user_id"));
        data->setCreateTime(resultSet->getString("create_time"));
        data->setUpdateTime(resultSet->getString("update_time"));
        return data;
    }
};

#endif // !_DRIVER_MAPPER_
