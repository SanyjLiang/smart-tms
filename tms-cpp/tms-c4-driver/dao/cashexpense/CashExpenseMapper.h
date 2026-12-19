#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: H-DEAL
 @Date: 2026/11/29 10:00:00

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
#ifndef _CASHEXPENSEMAPPER_H_
#define _CASHEXPENSEMAPPER_H_

#include "Mapper.h"
#include "domain/do/car-cost/CashExpenseViewDO.h"

// Map one joined cash expense row into a CashExpenseViewDO object.
class CashExpenseMapper : public Mapper<PtrCashExpenseViewDO>
{
public:
    PtrCashExpenseViewDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<CashExpenseViewDO>();
        data->setTabulationId(resultSet->getInt64("tabulation_id"));
        data->setWaybillId(resultSet->isNull("waybill_id") ? 0 : resultSet->getInt64("waybill_id"));
        data->setModuleId(resultSet->getInt64("module_id"));
        data->setModuleType(resultSet->getInt("module_type"));
        data->setAmount(resultSet->getDouble("amount"));
        data->setAuditStatus(resultSet->getInt("audit_status"));
        data->setAuditRemark(resultSet->isNull("audit_remark") ? std::string("") : resultSet->getString("audit_remark").asStdString());
        data->setDriverId(resultSet->getInt64("driver_id"));
        data->setVehicleId(resultSet->getInt64("vehicle_id"));
        data->setCategoryId(resultSet->isNull("category_id") ? 0 : resultSet->getInt64("category_id"));
        data->setCreateTime(resultSet->getString("create_time").asStdString());
        data->setCashPayId(resultSet->isNull("cash_pay_id") ? 0 : resultSet->getInt64("cash_pay_id"));
        data->setRemark(resultSet->isNull("remark") ? std::string("") : resultSet->getString("remark").asStdString());
        data->setAttachment(resultSet->isNull("attachment") ? std::string("") : resultSet->getString("attachment").asStdString());
        data->setCategoryName(resultSet->isNull("category_name") ? std::string("") : resultSet->getString("category_name").asStdString());
        data->setPayee(resultSet->isNull("payee") ? std::string("") : resultSet->getString("payee").asStdString());
        data->setCostTime(resultSet->isNull("cost_time") ? std::string("") : resultSet->getString("cost_time").asStdString());
        return data;
    }
};

#endif // !_CASHEXPENSEMAPPER_H_
