#pragma once
#ifndef _EMPLOYEE_NAME_MAPPER_
#define _EMPLOYEE_NAME_MAPPER_

#include "Mapper.h"
#include "domain/do/selection/EmployeeDO.h"

class EmployeeNameMapper : public Mapper<PtrEmployeeDO>
{
public:
	PtrEmployeeDO mapper(ResultSet* resultSet) const override
	{
		PtrEmployeeDO data = std::make_shared<EmployeeDO>();
		data->setEmployeeId(resultSet->getUInt64("employee_id"));
		if (!resultSet->isNull("actual_name"))
			data->setActualName(resultSet->getString("actual_name"));
		return data;
	}
};

#endif
