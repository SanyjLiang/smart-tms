#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Andy
 @Date: 2026/11/23 19:45:00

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
#ifndef _WAYBILLRECEIVECOSTDO_H_
#define _WAYBILLRECEIVECOSTDO_H_

#include "DoInclude.h"

#include <cstdint>
/*
 * Waybill receivable cost DO, mapped from table t_waybill_receive_cost.
 */
class WaybillReceiveCostDO : public BaseDO {
    // Primary key
    MYSQL_SYNTHESIZE(uint64_t, waybillReceiveCostId, WaybillReceiveCostId);
    // Waybill id
    MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
    // Cost item id
    MYSQL_SYNTHESIZE(uint64_t, costItemId, CostItemId);
    // Cost item type
    MYSQL_SYNTHESIZE(int, costItemType, CostItemType);
    // Cost item category
    MYSQL_SYNTHESIZE(int, costItemCategory, CostItemCategory);
    // Cost item name
    MYSQL_SYNTHESIZE(std::string, costItemName, CostItemName);
    // Cost amount
    MYSQL_SYNTHESIZE(double, costAmount, CostAmount);
    // Remark
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    // Create time
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    // Update time
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
    WaybillReceiveCostDO() : BaseDO("t_waybill_receive_cost") {
        MYSQL_ADD_FIELD_PK("waybill_receive_cost_id", "ull", waybillReceiveCostId);
        MYSQL_ADD_FIELD("waybill_id", "ull", waybillId);
        MYSQL_ADD_FIELD("cost_item_id", "ull", costItemId);
        MYSQL_ADD_FIELD("cost_item_type", "i", costItemType);
        MYSQL_ADD_FIELD("cost_item_category", "i", costItemCategory);
        MYSQL_ADD_FIELD("cost_item_name", "s", costItemName);
        MYSQL_ADD_FIELD("cost_amount", "d", costAmount);
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
    }
};

typedef std::shared_ptr<WaybillReceiveCostDO> PtrWaybillReceiveCostDO;

#endif // !_WAYBILLRECEIVECOSTDO_H_
