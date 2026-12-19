/*
 Copyright Zero One Star. All rights reserved.

 @Author: Serendipity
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
#include "OilCardDAO.h"

namespace
{
    class OilCardMapper : public Mapper<PtrOilCardDO>
    {
    public:
        PtrOilCardDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<OilCardDO>();
            data->setOilCardId(rs->getInt64("oil_card_id"));
            data->setOilCardNo(rs->getString("oil_card_no"));
            data->setEnterpriseId(rs->getInt64("enterprise_id"));
            data->setType(rs->getInt("type"));
            data->setUseDriverId(rs->getInt64("use_driver_id"));
            data->setDisabledFlag(rs->getBoolean("disabled_flag"));
            data->setDeletedFlag(rs->getBoolean("deleted_flag"));
            return data;
        }
    };
}

std::list<PtrOilCardDO> OilCardDAO::queryByDriverId(int64_t driverId, int64_t enterpriseId)
{
    const std::string sql = "SELECT oil_card_id,oil_card_no,enterprise_id,type,use_driver_id,disabled_flag,deleted_flag "
                            "FROM t_oil_card WHERE use_driver_id=? AND enterprise_id=? AND disabled_flag=0 AND deleted_flag=0 ORDER BY type,oil_card_id";
    return sqlSession->executeQuery<PtrOilCardDO>(sql, OilCardMapper(), "%ll%ll", driverId, enterpriseId);
}
