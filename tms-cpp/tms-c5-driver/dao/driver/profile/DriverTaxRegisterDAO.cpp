/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yiqi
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
#include "DriverTaxRegisterDAO.h"

namespace
{
    class DriverTaxRegisterMapper : public Mapper<PtrDriverTaxRegisterDO>
    {
    public:
        PtrDriverTaxRegisterDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<DriverTaxRegisterDO>();
            data->setBankId(rs->getInt64("bank_id"));
            data->setDriverId(rs->getInt64("driver_id"));
            data->setName(rs->getString("name"));
            data->setIdCard(rs->getString("id_card"));
            data->setPhone(rs->getString("phone"));
            data->setAddress(rs->getString("address"));
            data->setIdCardFrontAttachment(rs->getString("id_card_front_attachment"));
            data->setCreateTime(rs->getString("create_time"));
            data->setUpdateTime(rs->getString("update_time"));
            return data;
        }
    };
}

PtrDriverTaxRegisterDO DriverTaxRegisterDAO::queryByDriverId(int64_t driverId)
{
    const std::string sql = "SELECT bank_id,driver_id,name,id_card,phone,address,id_card_front_attachment,create_time,update_time "
                            "FROM t_driver_tax_register WHERE driver_id=? LIMIT 1";
    return sqlSession->executeQueryOne<PtrDriverTaxRegisterDO>(sql, DriverTaxRegisterMapper(), "%ll", driverId);
}
