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
#ifndef _WAYBILL_WAYBILL_VO_H_
#define _WAYBILL_WAYBILL_VO_H_

#include "domain/GlobalInclude.h"
#include "domain/dto/waybill/WaybillDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response of the waybill detail endpoint.
 */
class WaybillDetailJsonVO : public JsonVO<WaybillDetailDTO::Wrapper>
{
	DTO_INIT(WaybillDetailJsonVO, JsonVO<WaybillDetailDTO::Wrapper>);
};

/**
 * Response of the load / unload record list endpoint.
 */
class LoadUnloadRecordListJsonVO : public JsonVO<LoadUnloadRecordListDTO::Wrapper>
{
	DTO_INIT(LoadUnloadRecordListJsonVO, JsonVO<LoadUnloadRecordListDTO::Wrapper>);
};

/**
 * Response of the load / unload record endpoints.
 */
class LoadUnloadJsonVO : public JsonVO<LoadUnloadDetailDTO::Wrapper>
{
	DTO_INIT(LoadUnloadJsonVO, JsonVO<LoadUnloadDetailDTO::Wrapper>);
};

/**
 * Data payload of the modify lead seal endpoint.
 */
class ModifyLeadSealVO : public oatpp::DTO
{
	DTO_INIT(ModifyLeadSealVO, DTO);

	DTO_FIELD(UInt64, waybillId) = 10001;
	DTO_FIELD_INFO(waybillId) { info->description = ZH_WORDS_GETTER("waybill.field.waybillId"); info->required = true; }

	DTO_FIELD(String, leadSealNumber) = "SEAL-20241005001";
	DTO_FIELD_INFO(leadSealNumber) { info->description = ZH_WORDS_GETTER("waybill.field.leadSealNumber"); info->required = true; }

	DTO_FIELD(String, updateTime) = "2024-10-05 10:00:00";
	DTO_FIELD_INFO(updateTime) { info->description = ZH_WORDS_GETTER("waybill.field.uploadTime"); info->required = true; }
};

/**
 * Response of the modify lead seal endpoint.
 */
class ModifyLeadSealJsonVO : public JsonVO<ModifyLeadSealVO::Wrapper>
{
	DTO_INIT(ModifyLeadSealJsonVO, JsonVO<ModifyLeadSealVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILL_WAYBILL_VO_H_
