#pragma once
#ifndef _GOODSMAPPER_H_
#define _GOODSMAPPER_H_

#include "Mapper.h"
#include "domain/do/order/GoodsDO.h"

// 货物结果集映射器
class GoodsMapper : public Mapper<PtrGoodsDO>
{
public:
    PtrGoodsDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<GoodsDO>();
        data->setGoodsId(resultSet->getInt64("goods_id"));
        data->setEnterpriseId(resultSet->getInt64("enterprise_id"));
        data->setGoodsName(resultSet->getString("goods_name"));
        data->setGoodsType(resultSet->getString("goods_type"));
        data->setSort(resultSet->getInt("sort"));
        data->setDeletedFlag(resultSet->getInt("deleted_flag"));
        data->setCreateUserId(resultSet->getInt64("create_user_id"));
        data->setCreateUserName(resultSet->getString("create_user_name"));
        data->setCreateTime(resultSet->getString("create_time"));
        data->setUpdateTime(resultSet->getString("update_time"));
        return data;
    }
};

#endif // !_GOODSMAPPER_H_