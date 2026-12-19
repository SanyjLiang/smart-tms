#pragma once
#ifndef _BUSSINESSTYPEMAPPER_H_
#define _BUSSINESSTYPEMAPPER_H_

#include "Mapper.h"
#include "domain/do/order/BussinessTypeDO.h"

// 业务类型结果集映射器
class BussinessTypeMapper : public Mapper<PtrBussinessTypeDO>
{
public:
    PtrBussinessTypeDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<BussinessTypeDO>();
        data->setBusinessTypeId(resultSet->getInt64("business_type_id"));
        data->setBusinessTypeName(resultSet->getString("business_type_name"));
        data->setBusinessTypeCode(resultSet->getString("business_type_code"));
        data->setEnterpriseId(resultSet->getInt64("enterprise_id"));
        data->setTripType(resultSet->getInt("trip_type"));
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

#endif // !_BUSSINESSTYPEMAPPER_H_