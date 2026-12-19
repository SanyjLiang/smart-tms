/*
 Copyright Zero One Star. All rights reserved.

 @Author: Mo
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
#include "DriverBankDAO.h"

namespace
{
    class DriverBankMapper : public Mapper<PtrDriverBankDO>
    {
    public:
        PtrDriverBankDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<DriverBankDO>();
            data->setBankId(rs->getInt64("bank_id"));
            data->setDriverId(rs->getInt64("driver_id"));
            data->setBankType(rs->getString("bank_type"));
            data->setBankName(rs->getString("bank_name"));
            data->setBankBranchName(rs->getString("bank_branch_name"));
            data->setAccountName(rs->getString("account_name"));
            data->setBankAccount(rs->getString("bank_account"));
            data->setBankCardFrontAttachment(rs->getString("bank_card_front_attachment"));
            data->setDefaultFlag(rs->getBoolean("default_flag"));
            data->setTaxpayerFlag(rs->getBoolean("taxpayer_flag"));
            data->setDeletedFlag(rs->getBoolean("deleted_flag"));
            data->setCreateUserId(rs->getInt64("create_user_id"));
            data->setCreateUserName(rs->getString("create_user_name"));
            data->setCreateUserType(rs->getInt("create_user_type"));
            data->setCreateUserTypeDesc(rs->getString("create_user_type_desc"));
            data->setCreateTime(rs->getString("create_time"));
            data->setUpdateTime(rs->getString("update_time"));
            return data;
        }
    };
}

PtrDriverBankDO DriverBankDAO::queryById(int64_t bankId, int64_t driverId, int64_t enterpriseId)
{
    const std::string sql = "SELECT b.bank_id,b.driver_id,b.bank_type,b.bank_name,b.bank_branch_name,b.account_name,"
                            "b.bank_account,b.bank_card_front_attachment,b.default_flag,b.taxpayer_flag,b.deleted_flag,"
                            "b.create_user_id,b.create_user_name,b.create_user_type,b.create_user_type_desc,b.create_time,b.update_time "
                            "FROM t_driver_bank b INNER JOIN t_driver d ON d.driver_id=b.driver_id "
                            "WHERE b.bank_id=? AND b.driver_id=? AND d.enterprise_id=? AND d.deleted_flag=0 AND b.deleted_flag=0";
    return sqlSession->executeQueryOne<PtrDriverBankDO>(sql, DriverBankMapper(), "%ll%ll%ll", bankId, driverId, enterpriseId);
}

std::list<PtrDriverBankDO> DriverBankDAO::queryByDriverId(int64_t driverId, int64_t enterpriseId)
{
    const std::string sql = "SELECT b.bank_id,b.driver_id,b.bank_type,b.bank_name,b.bank_branch_name,b.account_name,"
                            "b.bank_account,b.bank_card_front_attachment,b.default_flag,b.taxpayer_flag,b.deleted_flag,"
                            "b.create_user_id,b.create_user_name,b.create_user_type,b.create_user_type_desc,b.create_time,b.update_time "
                            "FROM t_driver_bank b INNER JOIN t_driver d ON d.driver_id=b.driver_id "
                            "WHERE b.driver_id=? AND d.enterprise_id=? AND d.deleted_flag=0 AND b.deleted_flag=0 "
                            "ORDER BY b.default_flag DESC,b.bank_id";
    return sqlSession->executeQuery<PtrDriverBankDO>(sql, DriverBankMapper(), "%ll%ll", driverId, enterpriseId);
}

bool DriverBankDAO::existsByDriverAndAccount(int64_t driverId, const std::string& bankAccount, int64_t excludeBankId)
{
    const std::string sql = "SELECT COUNT(*) FROM t_driver_bank WHERE driver_id=? AND bank_account=? AND deleted_flag=0 AND bank_id<>?";
    return sqlSession->executeQueryNumerical(sql, "%ll%s%ll", driverId, bankAccount, excludeBankId) > 0;
}

int DriverBankDAO::clearDefaultFlag(int64_t driverId, int64_t excludeBankId)
{
    const std::string sql = "UPDATE t_driver_bank SET default_flag=0 WHERE driver_id=? AND bank_id<>? AND deleted_flag=0";
    return sqlSession->executeUpdate(sql, "%ll%ll", driverId, excludeBankId);
}
