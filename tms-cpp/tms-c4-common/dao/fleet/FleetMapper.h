#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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

#include "FleetDAO.h"

class FleetMapper final : public Mapper<std::shared_ptr<FleetDO>>
{
public:
    std::shared_ptr<FleetDO> mapper(sql::ResultSet* result) const override
    {
        auto data = std::make_shared<FleetDO>();
        data->setFleetId(result->getInt64("item_id"));
        data->setFleetName(result->getString("fleet_name").asStdString());
        data->setCaptainName(result->getString("captain_name").asStdString());
        data->setCaptainPhone(result->getString("captain_phone").asStdString());
        data->setAuditStatus(result->getInt("audit_status"));
        return data;
    }
};
