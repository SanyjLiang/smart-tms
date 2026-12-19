#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 10:59:38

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
#ifndef _MODIFY_SEAL_NUMBER_DTO_
#define _MODIFY_SEAL_NUMBER_DTO_
#include "../../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 铅封传输对象（用于修改运单的铅封号）
 */
class ModifySealNumberDTO : public oatpp::DTO
{
	DTO_INIT(ModifySealNumberDTO, DTO);

	//运单自增id
	API_DTO_FIELD_REQUIRE(Int64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"), true);

	//铅封
	API_DTO_FIELD_REQUIRE(String, leadSealNumber, ZH_WORDS_GETTER("waybill.field.leadSealNumber"), true);

};



#include OATPP_CODEGEN_END(DTO)
#endif // !_MODIFY_SEAL_NUMBER_DTO_