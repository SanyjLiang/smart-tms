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
#include "stdafx.h"
#include "DriverBankDAO.h"
#include "DriverBankMapper.h"

std::list<PtrDriverBankDO> DriverBankDAO::selectByDriverId(int64_t driverId)
{
    string sql =
        "SELECT bank_id, driver_id, bank_type, bank_name, bank_branch_name, "
        "account_name, bank_account, bank_card_front_attachment, "
        "default_flag, taxpayer_flag, deleted_flag, create_user_id, "
        "create_user_name, create_user_type, create_user_type_desc, "
        "create_time, update_time "
        "FROM t_driver_bank "
        "WHERE driver_id = ? AND deleted_flag = 0 "
        "ORDER BY default_flag DESC, bank_id ASC";

    return sqlSession->executeQuery<PtrDriverBankDO>(sql , DriverBankMapper() , "%ll" , driverId);
}
