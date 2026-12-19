#pragma once
#ifndef _CABINETMAPPER_H_
#define _CABINETMAPPER_H_

#include "Mapper.h"
#include "domain/do/order/CabinetDO.h"

// 柜型结果集映射器
class CabinetMapper : public Mapper<PtrCabinetDO>
{
public:
    PtrCabinetDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<CabinetDO>();
        data->setCabinetId(resultSet->getInt64("cabinet_id"));
        data->setCabinetName(resultSet->getString("cabinet_name"));
        data->setEnterpriseId(resultSet->getInt64("enterprise_id"));
        data->setTare(resultSet->getDouble("tare"));
        data->setDefaultFlag(resultSet->getInt("default_flag"));
        data->setDisabledFlag(resultSet->getInt("disabled_flag"));
        data->setDeletedFlag(resultSet->getInt("deleted_flag"));
        data->setCreateUserId(resultSet->getInt64("create_user_id"));
        data->setCreateUserName(resultSet->getString("create_user_name"));
        data->setCreateTime(resultSet->getString("create_time"));
        data->setUpdateTime(resultSet->getString("update_time"));
        return data;
    }
};

#endif // !_CABINETMAPPER_H_