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
#include "stdafx.h"
#include "OrderPathDAO.h"

namespace
{
    class OrderPathMapper : public Mapper<PtrOrderPathDO>
    {
    public:
        PtrOrderPathDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<OrderPathDO>();
            data->setOrderPathId(rs->getInt64("order_path_id"));
            data->setOrderId(rs->getString("order_id"));
            data->setType(rs->getInt("type"));
            data->setProvince(rs->getString("province"));
            data->setProvinceName(rs->getString("province_name"));
            data->setCity(rs->getString("city"));
            data->setCityName(rs->getString("city_name"));
            data->setDistrict(rs->getString("district"));
            data->setDistrictName(rs->getString("district_name"));
            data->setAddress(rs->getString("address"));
            data->setContactName(rs->getString("contact_name"));
            data->setContactPhone(rs->getString("contact_phone"));
            return data;
        }
    };
}

std::list<PtrOrderPathDO> OrderPathDAO::queryByOrderId(int64_t orderId)
{
    const std::string sql = "SELECT order_path_id,order_id,type,province,province_name,city,city_name,district,district_name,address,contact_name,contact_phone "
                            "FROM t_order_path WHERE order_id=? ORDER BY type,order_path_id";
    return sqlSession->executeQuery<PtrOrderPathDO>(sql, OrderPathMapper(), "%ll", orderId);
}
