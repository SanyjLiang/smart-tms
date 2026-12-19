#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: dev
 @Date: 2026/11/23 13:36:00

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
#ifndef _DELETE_VEHICLE_MAPPER_
#define _DELETE_VEHICLE_MAPPER_

#include "Mapper.h"
#include "domain/do/yirihuaqi/DeleteVehicleDO.h"

/**
 * Map one result set row into a DeleteVehicleDO value.
 */
class DeleteVehicleMapper : public Mapper<DeleteVehicleDO>
{
public:
	DeleteVehicleDO mapper(ResultSet* resultSet) const override
	{
		DeleteVehicleDO data;
		data.setVehicleId(resultSet->getString(1));
		data.setEnterpriseId(resultSet->getString(2));
		data.setVehicleNumber(resultSet->getString(3));
		data.setVehicleType(resultSet->getString(4));
		data.setOwner(resultSet->getString(5));
		data.setAuditStatus(resultSet->getInt(6));
		data.setDisabledFlag(resultSet->getInt(7));
		data.setDeletedFlag(resultSet->getInt(8));
		data.setCreateTime(resultSet->getString(9));
		data.setUpdateTime(resultSet->getString(10));
		return data;
	}
};

/**
 * Map one result set row into a DeleteVehicleDO smart pointer.
 */
class PtrDeleteVehicleMapper : public Mapper<PtrDeleteVehicleDO>
{
public:
	PtrDeleteVehicleDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<DeleteVehicleDO>();
		data->setVehicleId(resultSet->getString(1));
		data->setEnterpriseId(resultSet->getString(2));
		data->setVehicleNumber(resultSet->getString(3));
		data->setVehicleType(resultSet->getString(4));
		data->setOwner(resultSet->getString(5));
		data->setAuditStatus(resultSet->getInt(6));
		data->setDisabledFlag(resultSet->getInt(7));
		data->setDeletedFlag(resultSet->getInt(8));
		data->setCreateTime(resultSet->getString(9));
		data->setUpdateTime(resultSet->getString(10));
		return data;
	}
};

#endif // !_DELETE_VEHICLE_MAPPER_
