#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/11/25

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
#include "../DoInclude.h"
#include <cstdint>

class WaybillGoodsDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::uint64_t, waybillGoodsId, WaybillGoodsId);
    MYSQL_SYNTHESIZE(std::uint64_t, waybillId, WaybillId);
    MYSQL_SYNTHESIZE(std::uint64_t, orderId, OrderId);
    MYSQL_SYNTHESIZE(std::uint64_t, orderGoodsId, OrderGoodsId);
    MYSQL_SYNTHESIZE(std::string, goodsType, GoodsType);
    MYSQL_SYNTHESIZE(std::string, goodsName, GoodsName);
    MYSQL_SYNTHESIZE(std::string, goodsQuantity, GoodsQuantity);
    MYSQL_SYNTHESIZE(std::int32_t, goodsUnit, GoodsUnit);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
    WaybillGoodsDO() : BaseDO("t_waybill_goods")
    {
        MYSQL_ADD_FIELD_PK("waybill_goods_id", "ull", waybillGoodsId);
        MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ull", waybillId, false);
        MYSQL_ADD_FIELD_NULLABLE("order_id", "ull", orderId, false);
        MYSQL_ADD_FIELD_NULLABLE("order_goods_id", "ull", orderGoodsId, false);
        MYSQL_ADD_FIELD_NULLABLE("goods_type", "s", goodsType, false);
        MYSQL_ADD_FIELD_NULLABLE("goods_name", "s", goodsName, false);
        MYSQL_ADD_FIELD_NULLABLE("goods_quantity", "s", goodsQuantity, false);
        MYSQL_ADD_FIELD_NULLABLE("goods_unit", "i", goodsUnit, false);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
    }

    WaybillGoodsDO(WaybillGoodsDO&&) = delete;
    WaybillGoodsDO& operator=(WaybillGoodsDO&&) = delete;
};

using PtrWaybillGoodsDO = std::shared_ptr<WaybillGoodsDO>;
