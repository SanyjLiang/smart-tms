#pragma once
#ifndef _FLEET_BANK_MAPPER_
#define _FLEET_BANK_MAPPER_

#include "Mapper.h"
#include "domain/do/FleetBankDO.h"

/**
 * Result mapper of the fleet bank card list query.
 */
class FleetBankMapper : public Mapper<PtrFleetBankDO>
{
public:
	PtrFleetBankDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<FleetBankDO>();

		data->setBankId(resultSet->getUInt64("bank_id"));
		data->setFleetId(resultSet->getUInt64("fleet_id"));
		data->setBankType(resultSet->isNull("bank_type") ? "" :
			resultSet->getString("bank_type").asStdString());
		data->setBankName(resultSet->getString("bank_name").asStdString());
		data->setBankBranchName(resultSet->getString("bank_branch_name").asStdString());
		data->setAccountName(resultSet->getString("account_name").asStdString());
		data->setBankAccount(resultSet->getString("bank_account").asStdString());
		data->setAttachment(resultSet->isNull("attachment") ? "" :
			resultSet->getString("attachment").asStdString());
		data->setDefaultFlag(resultSet->getInt("default_flag"));
		data->setDeletedFlag(resultSet->getInt("deleted_flag"));
		data->setUpdateTime(resultSet->getString("update_time").asStdString());
		data->setCreateTime(resultSet->getString("create_time").asStdString());

		return data;
	}
};

#endif // !_FLEET_BANK_MAPPER_
