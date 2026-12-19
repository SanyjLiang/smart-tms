#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lixiangwan
 @Date: 2026/12/12 22:00:00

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
#ifndef _AGREEMENT_VO_
#define _AGREEMENT_VO_

#include "../../GlobalInclude.h"
#include "../../dto/my/AgreementDTO.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * View object of agreement page, aligned with the OpenAPI schema AgreementVO.
 */
class AgreementVO : public oatpp::DTO
{
	DTO_INIT(AgreementVO, DTO);
	// Agreement type, user_agreement or privacy
	DTO_FIELD(String, type);
	DTO_FIELD_INFO(type) { info->description = ZH_WORDS_GETTER("my.field.type"); }
	// Agreement body in HTML
	DTO_FIELD(String, content);
	DTO_FIELD_INFO(content) { info->description = ZH_WORDS_GETTER("my.field.content"); }
};

/**
 * Response wrapper of agreement interfaces, data is AgreementVO.
 */
class AgreementJsonVO : public JsonVO<AgreementVO::Wrapper>
{
	DTO_INIT(AgreementJsonVO, JsonVO<AgreementVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_AGREEMENT_VO_
