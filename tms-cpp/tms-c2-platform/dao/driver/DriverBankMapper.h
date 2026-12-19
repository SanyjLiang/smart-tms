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
#ifndef _DRIVER_BANK_MAPPER_
#define _DRIVER_BANK_MAPPER_

#include "Mapper.h"
#include "../../domain/do/driver/DriverBankDO.h"

class DriverBankMapper : public Mapper<PtrDriverBankDO>
{
public:
    PtrDriverBankDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<DriverBankDO>();
        data->setBankId(resultSet->getInt64("bank_id"));
        data->setDriverId(resultSet->getInt64("driver_id"));
        data->setBankType(resultSet->getString("bank_type"));
        data->setBankName(resultSet->getString("bank_name"));
        data->setBankBranchName(resultSet->getString("bank_branch_name"));
        data->setAccountName(resultSet->getString("account_name"));
        data->setBankAccount(resultSet->getString("bank_account"));
        data->setBankCardFrontAttachment(resultSet->getString("bank_card_front_attachment"));
        data->setDefaultFlag(resultSet->getInt("default_flag"));
        data->setTaxpayerFlag(resultSet->getInt("taxpayer_flag"));
        data->setDeletedFlag(resultSet->getInt("deleted_flag"));
        data->setCreateUserId(resultSet->getInt64("create_user_id"));
        data->setCreateUserName(resultSet->getString("create_user_name"));
        data->setCreateUserType(resultSet->getInt("create_user_type"));
        data->setCreateUserTypeDesc(resultSet->getString("create_user_type_desc"));
        data->setCreateTime(resultSet->getString("create_time"));
        data->setUpdateTime(resultSet->getString("update_time"));
        return data;
    }
};

#endif // !_DRIVER_BANK_MAPPER_
