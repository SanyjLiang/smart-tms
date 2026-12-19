#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/12/03 14:58:34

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

#ifndef _UseragreementVO_H_
#define _UseragreementVO_H_

#include "domain/GlobalInclude.h"
#include "domain/dto/My/UseragreementDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response wrapper for the corresponding business data.
 */
class UseragreementJsonVO : public JsonVO<UseragreementDTO::Wrapper>
{
	DTO_INIT(UseragreementJsonVO, JsonVO<UseragreementDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // _UseragreementVO_H_