#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 22:20:00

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
#ifndef _LOAD_UNLOAD_EDIT_VO_
#define _LOAD_UNLOAD_EDIT_VO_

#include "domain/vo/JsonVO.h"
#include "domain/dto/waybill/LoadUnloadDetailDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response of the add / modify load / unload endpoints.
 * The saved record is returned with the same shape as the detail interface.
 */
class LoadUnloadEditJsonVO : public JsonVO<LoadUnloadDetailDTO::Wrapper>
{
	DTO_INIT(LoadUnloadEditJsonVO, JsonVO<LoadUnloadDetailDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_LOAD_UNLOAD_EDIT_VO_
