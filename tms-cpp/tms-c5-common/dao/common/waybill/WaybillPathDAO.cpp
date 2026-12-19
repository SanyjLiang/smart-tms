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
#include "stdafx.h"
#include "WaybillPathDAO.h"

namespace
{
    class WaybillPathMapper : public Mapper<PtrWaybillPathDO>
    {
    public:
        PtrWaybillPathDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<WaybillPathDO>();
            data->setWaybillPathId(rs->getInt64("waybill_path_id"));
            data->setWaybillId(rs->getString("waybill_id"));
            data->setType(rs->getInt("type"));
            data->setProvinceName(rs->getString("province_name"));
            data->setCityName(rs->getString("city_name"));
            data->setDistrictName(rs->getString("district_name"));
            data->setAddress(rs->getString("address"));
            data->setContactName(rs->getString("contact_name"));
            data->setContactPhone(rs->getString("contact_phone"));
            return data;
        }
    };
}

std::list<PtrWaybillPathDO> WaybillPathDAO::queryByWaybillId(int64_t waybillId)
{
    const std::string sql = "SELECT waybill_path_id,waybill_id,type,province_name,city_name,district_name,address,contact_name,contact_phone "
                            "FROM t_waybill_path WHERE waybill_id=? ORDER BY type,waybill_path_id";
    return sqlSession->executeQuery<PtrWaybillPathDO>(sql, WaybillPathMapper(), "%s", std::to_string(waybillId));
}
