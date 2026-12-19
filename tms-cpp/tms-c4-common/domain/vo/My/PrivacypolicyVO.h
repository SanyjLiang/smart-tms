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

#ifndef _PrivacypolicyVO_H_
#define _PrivacypolicyVO_H_

#include "domain/GlobalInclude.h"
#include "domain/dto/My/PrivacypolicyDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response wrapper for the corresponding business data.
 */
class PrivacypolicyJsonVO : public JsonVO<PrivacypolicyDTO::Wrapper>
{
	DTO_INIT(PrivacypolicyJsonVO, JsonVO<PrivacypolicyDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // _PrivacypolicyVO_H_