#pragma once
/*
 Copyright Zero One Star. All rights reserved.

DTO: car-cost audit request body.
Maps to tabulation_id / audit_status / audit_remark.
auditStatus must be 2 (pass) or 3 (reject).
*/
#ifndef _CAR_COST_TABULATION_AUDIT_DTO_
#define _CAR_COST_TABULATION_AUDIT_DTO_

#include "../../domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class CarCostTabulationAuditDTO : public oatpp::DTO
{
	DTO_INIT(CarCostTabulationAuditDTO, DTO);

	API_DTO_FIELD_DEFAULT(Int64, tabulationId, ZH_WORDS_GETTER("cost.fields.tabulationId"));
	API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("cost.fields.auditStatus"));
	API_DTO_FIELD_DEFAULT(String, auditRemark, ZH_WORDS_GETTER("cost.fields.auditRemark"));

public:
	// Zero/empty defaults only: the controller validates every field,
	// so a missing parameter can never fall back to a sample record.
	CarCostTabulationAuditDTO()
	{
		tabulationId = v_int64(0);
		auditStatus = 0;
		auditRemark = "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CAR_COST_TABULATION_AUDIT_DTO_
