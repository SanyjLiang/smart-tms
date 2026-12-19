#pragma once

#ifndef _DRIVERBANKCARDLIST_MAPPER_
#define _DRIVERBANKCARDLIST_MAPPER_

#include "BaseDAO.h"
#include "../../domain/do/freedom/DriverBankCardListDO.h"

/**
 * 司机银行卡列表字段映射
 *
 * SELECT 字段顺序必须与下面的列号一致：
 * 1 bank_id
 * 2 bank_account
 * 3 driver_name
 */
class DriverBankCardListMapper : public Mapper<DriverBankCardListDO>
{
public:
	DriverBankCardListDO mapper(ResultSet* resultSet) const override
	{
		DriverBankCardListDO data;
		data.setBank_id(resultSet->getString(1));
		data.setBank_account(resultSet->getString(2));
		data.setDriver_name(resultSet->getString(3));
		return data;
	}
};

/**
 * 返回智能指针的映射器
 */
class PtrDriverBankCardListMapper : public Mapper<PtrDriverBankCardListDO>
{
public:
	PtrDriverBankCardListDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<DriverBankCardListDO>();
		data->setBank_id(resultSet->getString(1));
		data->setBank_account(resultSet->getString(2));
		data->setDriver_name(resultSet->getString(3));
		return data;
	}
};

#endif // !_DRIVERBANKCARDLIST_MAPPER_
