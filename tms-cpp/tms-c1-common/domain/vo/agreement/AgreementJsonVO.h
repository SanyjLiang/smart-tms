#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: liwo
 @Date: 2026/12/13 12:40:00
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
#ifndef _AGREEMENT_JSON_VO_H_
#define _AGREEMENT_JSON_VO_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/agreement_vo.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

//统一响应包装：{code, message, data:{type, content}}
class AgreementJsonVO : public JsonVO<AgreementVO::Wrapper>
{
	DTO_INIT(AgreementJsonVO, JsonVO<AgreementVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_AGREEMENT_JSON_VO_H_
