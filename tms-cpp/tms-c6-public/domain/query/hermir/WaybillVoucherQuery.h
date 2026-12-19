#pragma once

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class WaybillVoucherQuery : public oatpp::DTO
{
	DTO_INIT(WaybillVoucherQuery, DTO);

	DTO_FIELD(Int64, waybillVoucherId);
	DTO_FIELD_INFO(waybillVoucherId) {
		info->description = ZH_WORDS_GETTER("waybill-voucher.fields.id");
		info->required = true;
	}
};

#include OATPP_CODEGEN_END(DTO)
