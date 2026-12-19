#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
 @Date: 2026/11/27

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
#ifndef _WAYBILL_MAPPER_
#define _WAYBILL_MAPPER_
#include "Mapper.h"
#include "../../domain/do/waybill/WaybillDO.h"

class PtrWaybillMapper : public Mapper<PtrWaybillDO>
{
public:
    PtrWaybillDO mapper(ResultSet* resultSet) const override
    {
        auto waybill = std::make_shared<WaybillDO>();
        waybill->setWaybillId(resultSet->getInt64("waybill_id"));
        waybill->setWaybillNumber(
        resultSet->getString("waybill_number").asStdString());

        // 铅封号在数据库允许为空，有值时才填入DO
        if (!resultSet->isNull("lead_seal_number")) {
            waybill->setLeadSealNumber(
                resultSet->getString("lead_seal_number").asStdString());
        }

        return waybill;
    }
};

#endif // !_WAYBILL_MAPPER_