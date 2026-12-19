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
#ifndef _DICT_NAME_VO_
#define _DICT_NAME_VO_

#include "domain/vo/JsonVO.h"
#include "domain/dto/data_selection/DictValueDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response of the dictionary name list interface.
 */
class DictNameListJsonVO : public JsonVO<oatpp::List<DictValueDTO::Wrapper>>
{
	DTO_INIT(DictNameListJsonVO, JsonVO<oatpp::List<DictValueDTO::Wrapper>>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DICT_NAME_VO_
