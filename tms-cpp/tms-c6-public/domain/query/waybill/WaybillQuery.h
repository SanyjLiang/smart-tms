#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/13 10:00:00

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
#ifndef _WAYBILL_WAYBILL_QUERY_H_
#define _WAYBILL_WAYBILL_QUERY_H_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query of the waybill detail endpoint.
 */
class WaybillDetailQuery : public oatpp::DTO
{
	DTO_INIT(WaybillDetailQuery, DTO);

	DTO_FIELD(UInt64, waybillId);
	DTO_FIELD_INFO(waybillId) { info->description = ZH_WORDS_GETTER("waybill.field.waybillId"); info->required = true; }
};

/**
 * Query of the load / unload record list endpoint.
 */
class LoadUnloadRecordListQuery : public oatpp::DTO
{
	DTO_INIT(LoadUnloadRecordListQuery, DTO);

	DTO_FIELD(UInt64, waybillId);
	DTO_FIELD_INFO(waybillId) { info->description = ZH_WORDS_GETTER("waybill.field.waybillId"); info->required = true; }

	DTO_FIELD(Int32, type);
	DTO_FIELD_INFO(type) { info->description = ZH_WORDS_GETTER("waybill.field.loadUnloadType"); }
};

/**
 * Query of the load / unload record detail endpoint.
 */
class LoadUnloadDetailQuery : public oatpp::DTO
{
	DTO_INIT(LoadUnloadDetailQuery, DTO);

	DTO_FIELD(UInt64, voucherId);
	DTO_FIELD_INFO(voucherId) { info->description = ZH_WORDS_GETTER("waybill.field.voucherId"); info->required = true; }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILL_WAYBILL_QUERY_H_
