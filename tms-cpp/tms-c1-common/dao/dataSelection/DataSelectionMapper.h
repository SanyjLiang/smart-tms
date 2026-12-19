#pragma once
#ifndef _DATA_SELECTION_MAPPER_
#define _DATA_SELECTION_MAPPER_

#include "Mapper.h"
#include "domain/do/dataSelection/DriverDO.h"
#include "domain/do/dataSelection/VehicleDO.h"
#include "domain/do/dataSelection/BracketDO.h"

class DriverSelectionMapper : public Mapper<DriverDO>
{
public:
	DriverDO mapper(ResultSet* resultSet) const override
	{
		DriverDO data;
		data.setDriverId(resultSet->getInt64("driver_id"));
		data.setDriverName(resultSet->getString("driver_name"));
		data.setTelephone(resultSet->getString("telephone"));
		return data;
	}
};

class VehicleSelectionMapper : public Mapper<VehicleDO>
{
public:
	VehicleDO mapper(ResultSet* resultSet) const override
	{
		VehicleDO data;
		data.setVehicleId(resultSet->getInt64("vehicle_id"));
		if (!resultSet->isNull("vehicle_number"))
		{
			data.setVehicleNumber(resultSet->getString("vehicle_number"));
		}
		else
		{
			data.setVehicleNumber("");
		}
		return data;
	}
};

class BracketSelectionMapper : public Mapper<BracketDO>
{
public:
	BracketDO mapper(ResultSet* resultSet) const override
	{
		BracketDO data;
		data.setBracketId(resultSet->getInt64("bracket_id"));
		data.setBracketNo(resultSet->getString("bracket_no"));
		if (!resultSet->isNull("type"))
		{
			data.setType(resultSet->getString("type"));
		}
		else
		{
			data.setType("");
		}
		return data;
	}
};

#endif
