#pragma once

#ifndef _VEHICLE_QUERY_
#define _VEHICLE_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class VehicleQuery : public PageQuery
{
	DTO_INIT(VehicleQuery , PageQuery);

	API_DTO_FIELD_DEFAULT(String , keywords , ZH_WORDS_GETTER("vehicle.query-all.field.keywords"));
	API_DTO_FIELD_DEFAULT(String , vehicleType , ZH_WORDS_GETTER("vehicle.query-all.field.vehicleType"));
	API_DTO_FIELD_DEFAULT(Int32 , businessMode , ZH_WORDS_GETTER("vehicle.query-all.field.businessMode"));
	API_DTO_FIELD_DEFAULT(Int32 , auditStatus , ZH_WORDS_GETTER("vehicle.query-all.field.auditStatus"));
	API_DTO_FIELD_DEFAULT(Boolean , disabledFlag , ZH_WORDS_GETTER("vehicle.query-all.field.disabledFlag"));

public:
	std::string validate()
	{
		if(!pageIndex || pageIndex < 1)
			return ZH_WORDS_GETTER("driver.error.page-index");

		if(!pageSize || pageSize < 1 || pageSize > 500)
			return ZH_WORDS_GETTER("driver.error.page-size");

		if(businessMode && (businessMode < 1 || businessMode > 3))
			return ZH_WORDS_GETTER("driver.error.business-mode");

		if(auditStatus && (auditStatus < 1 || auditStatus > 3))
			return ZH_WORDS_GETTER("driver.error.vehicle-audit-status");

		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_VEHICLE_QUERY_
