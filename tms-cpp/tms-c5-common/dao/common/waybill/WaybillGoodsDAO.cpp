/*
 Copyright Zero One Star. All rights reserved.

 @Author: R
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
#include "WaybillGoodsDAO.h"

namespace
{
    class WaybillGoodsMapper : public Mapper<PtrWaybillGoodsDO>
    {
    public:
        PtrWaybillGoodsDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<WaybillGoodsDO>();
            data->setWaybillGoodsId(rs->getInt64("waybill_goods_id"));
            data->setWaybillId(rs->getInt64("waybill_id"));
            data->setOrderId(rs->getInt64("order_id"));
            data->setGoodsType(rs->getString("goods_type"));
            data->setGoodsName(rs->getString("goods_name"));
            data->setGoodsQuantity(rs->getDouble("goods_quantity"));
            data->setGoodsUnit(rs->getInt("goods_unit"));
            data->setRemark(rs->getString("remark"));
            return data;
        }
    };
}

std::list<PtrWaybillGoodsDO> WaybillGoodsDAO::queryByWaybillId(int64_t waybillId)
{
    const std::string sql = "SELECT waybill_goods_id,waybill_id,order_id,goods_type,goods_name,goods_quantity,goods_unit,remark "
                            "FROM t_waybill_goods WHERE waybill_id=? ORDER BY waybill_goods_id";
    return sqlSession->executeQuery<PtrWaybillGoodsDO>(sql, WaybillGoodsMapper(), "%ll", waybillId);
}
