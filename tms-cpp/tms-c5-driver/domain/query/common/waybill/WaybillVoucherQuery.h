#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: R
 @Date: 2026/11/28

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
#ifndef _WAYBILL_VOUCHER_QUERY_
#define _WAYBILL_VOUCHER_QUERY_

#include "domain/GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query object of the loading/unloading voucher list.
 * The page parameters (pageIndex, pageSize) are inherited from PageQuery.
 */
class WaybillVoucherQuery : public PageQuery
{
	DTO_INIT(WaybillVoucherQuery, PageQuery);
	DTO_FIELD(Int64, waybillId);
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.waybill_id");
		info->required = true;
	}
	DTO_FIELD(Int32, type);
	DTO_FIELD_INFO(type) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.type_query");
		info->required = false;
	}
public:
	// Validate the query, an empty string means valid.
	std::string validate() const
	{
		if (!pageIndex || pageIndex.getValue(0) == 0)
			return "pageIndex must be greater than 0.";
		if (!pageSize || pageSize.getValue(0) == 0 || pageSize.getValue(0) > 100)
			return "pageSize must be between 1 and 100.";
		if (!waybillId || waybillId.getValue(0) <= 0)
			return "waybillId must be greater than 0.";
		if (type && type.getValue(0) != 1 && type.getValue(0) != 2)
			return "type must be 1 or 2.";
		return "";
	}
};

class WaybillVoucherDetailQuery : public oatpp::DTO
{
	DTO_INIT(WaybillVoucherDetailQuery, DTO);
	DTO_FIELD(Int64, waybillVoucherId);
	DTO_FIELD_INFO(waybillVoucherId) {
		info->description = ZH_WORDS_GETTER("waybill.voucher.field.waybill_voucher_id");
		info->required = true;
	}
public:
	// Validate the query, an empty string means valid.
	std::string validate() const
	{
		if (!waybillVoucherId || waybillVoucherId.getValue(0) <= 0)
			return "waybillVoucherId must be greater than 0.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_VOUCHER_QUERY_
