#pragma once

#ifndef _DRIVEROILCARDLIST_MAPPER_
#define _DRIVEROILCARDLIST_MAPPER_

#include "BaseDAO.h"
#include "../../domain/do/freedom/DriverOilCardListDO.h"

/**
 * 司机油卡列表字段映射
 *
 * SELECT 字段顺序必须与下面的列号一致：
 * 1 oil_card_id
 * 2 oil_card_no
 * 3 type
 * 4 balance
 */
class DriverOilCardListMapper : public Mapper<DriverOilCardListDO>
{
public:
	DriverOilCardListDO mapper(ResultSet* resultSet) const override
	{
		DriverOilCardListDO data;
		data.setOil_card_id(resultSet->getString(1));
		data.setOil_card_no(resultSet->getString(2));
		data.setType(resultSet->getInt(3));
		data.setBalance(resultSet->getDouble(4));
		return data;
	}
};

/**
 * 返回智能指针的映射器
 */
class PtrDriverOilCardListMapper : public Mapper<PtrDriverOilCardListDO>
{
public:
	PtrDriverOilCardListDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<DriverOilCardListDO>();
		data->setOil_card_id(resultSet->getString(1));
		data->setOil_card_no(resultSet->getString(2));
		data->setType(resultSet->getInt(3));
		data->setBalance(resultSet->getDouble(4));
		return data;
	}
};

#endif // !_DRIVEROILCARDLIST_MAPPER_
