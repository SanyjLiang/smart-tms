#pragma once
#ifndef _EMPLOYEE_MAPPER_
#define _EMPLOYEE_MAPPER_
#include "Mapper.h"
#include "domain/do/employee/EmployeeDO.h"

// ºÍ EmployeeSelectDAO µÄ SELECT Ò»ÖÂ
// 1 employee_id   2 actual_name
class EmployeeMapper : public Mapper<EmployeeDO> {
public:
	EmployeeDO mapper(ResultSet* rs) const override {
		EmployeeDO data;
		data.setEmployeeId(rs->getInt64(1));
		data.setActualName(rs->getString(2));
		return data;
	}
};
#endif