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
#include "WaybillVoucherDAO.h"

namespace
{
    class WaybillVoucherMapper : public Mapper<PtrWaybillVoucherDO>
    {
    public:
        PtrWaybillVoucherDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<WaybillVoucherDO>();
            data->setWaybillVoucherId(rs->getInt64("waybill_voucher_id"));
            data->setWaybillId(rs->getInt64("waybill_id"));
            data->setType(rs->getInt("type"));
            data->setAttachment(rs->getString("attachment"));
            data->setSceneAttachment(rs->getString("scene_attachment"));
            data->setPoundListAttachment(rs->getString("pound_list_attachment"));
            data->setLocation(rs->getString("location"));
            data->setLongitude(rs->getDouble("longitude"));
            data->setLatitude(rs->getDouble("latitude"));
            data->setAdcode(rs->getString("adcode"));
            data->setCreateUserId(rs->getInt64("create_user_id"));
            data->setCreateUserName(rs->getString("create_user_name"));
            data->setCreateUserType(rs->getInt("create_user_type"));
            data->setCreateUserTypeDesc(rs->getString("create_user_type_desc"));
            data->setCreateTime(rs->getString("create_time"));
            return data;
        }
    };

    std::string buildCondition(const WaybillVoucherQuery::Wrapper& query, SqlParams& params)
    {
        std::string condition = " WHERE waybill_id=? AND type IN (1,2)";
        SQLPARAMS_PUSH(params, "ll", int64_t, query->waybillId.getValue(0));
        if (query->type)
        {
            condition += " AND type=?";
            SQLPARAMS_PUSH(params, "i", int, query->type.getValue(0));
        }
        return condition;
    }
}

uint64_t WaybillVoucherDAO::countPage(const WaybillVoucherQuery::Wrapper& query)
{
    SqlParams params;
    return sqlSession->executeQueryNumerical("SELECT COUNT(*) FROM t_waybill_voucher" + buildCondition(query, params), params);
}

std::list<PtrWaybillVoucherDO> WaybillVoucherDAO::selectPage(const WaybillVoucherQuery::Wrapper& query)
{
    SqlParams params;
    std::string sql = "SELECT waybill_voucher_id,waybill_id,type,attachment,scene_attachment,pound_list_attachment,location,longitude,latitude,adcode,"
                      "create_user_id,create_user_name,create_user_type,create_user_type_desc,create_time FROM t_waybill_voucher"
                      + buildCondition(query, params) + " ORDER BY create_time ASC,waybill_voucher_id ASC";
    sql += " LIMIT " + std::to_string((query->pageIndex.getValue(1) - 1) * query->pageSize.getValue(10)) + "," + std::to_string(query->pageSize.getValue(10));
    return sqlSession->executeQuery<PtrWaybillVoucherDO>(sql, WaybillVoucherMapper(), params);
}

PtrWaybillVoucherDO WaybillVoucherDAO::queryById(int64_t voucherId)
{
    const std::string sql = "SELECT waybill_voucher_id,waybill_id,type,attachment,scene_attachment,pound_list_attachment,"
                            "location,longitude,latitude,adcode,create_user_id,create_user_name,create_user_type,"
                            "create_user_type_desc,create_time FROM t_waybill_voucher WHERE waybill_voucher_id=?";
    return sqlSession->executeQueryOne<PtrWaybillVoucherDO>(sql, WaybillVoucherMapper(), "%ll", voucherId);
}

std::list<PtrWaybillVoucherDO> WaybillVoucherDAO::queryByWaybillId(int64_t waybillId)
{
    const std::string sql = "SELECT waybill_voucher_id,waybill_id,type,attachment,scene_attachment,pound_list_attachment,"
                            "location,longitude,latitude,adcode,create_user_id,create_user_name,create_user_type,"
                            "create_user_type_desc,create_time FROM t_waybill_voucher "
                            "WHERE waybill_id=? ORDER BY create_time ASC,waybill_voucher_id ASC";
    return sqlSession->executeQuery<PtrWaybillVoucherDO>(sql, WaybillVoucherMapper(), "%ll", waybillId);
}
