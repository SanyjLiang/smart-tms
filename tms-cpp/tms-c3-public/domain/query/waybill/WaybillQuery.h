#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/19 21:05:00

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
#ifndef _WAYBILL_QUERY_
#define _WAYBILL_QUERY_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Get waybill detail query object.
 */
class WaybillDetailQuery : public oatpp::DTO
{
	DTO_INIT(WaybillDetailQuery, DTO);

	// Waybill id
	DTO_FIELD(UInt64, waybillId);
	DTO_FIELD_INFO(waybillId) {
		info->required = true;
		info->description = ZH_WORDS_GETTER("waybill.field.waybill_id");
	}
};

/**
 * Get loading/unloading record list query object.
 */
class LoadUnloadRecordListQuery : public oatpp::DTO
{
	DTO_INIT(LoadUnloadRecordListQuery, DTO);

	// Voucher type: 1 loading, 2 unloading, it is optional
	DTO_FIELD(Int32, type);
	DTO_FIELD_INFO(type) {
		info->required = false;
		info->description = ZH_WORDS_GETTER("waybill.field.voucher_type");
	}

	// Waybill id
	DTO_FIELD(UInt64, waybillId);
	DTO_FIELD_INFO(waybillId) {
		info->required = true;
		info->description = ZH_WORDS_GETTER("waybill.field.waybill_id");
	}
};

/**
 * Get one loading/unloading record query object.
 */
class LoadUnloadDetailQuery : public oatpp::DTO
{
	DTO_INIT(LoadUnloadDetailQuery, DTO);

	// Voucher id
	DTO_FIELD(UInt64, voucherId);
	DTO_FIELD_INFO(voucherId) {
		info->required = true;
		info->description = ZH_WORDS_GETTER("waybill.field.voucher_id");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_QUERY_
