#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: VerdandiSkuld(Kugelblize)
 @Date: 2026/11/28 04:30:00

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
#ifndef _DICT_OPTION_VO_
#define _DICT_OPTION_VO_

#include "../../GlobalInclude.h"
#include "../../dto/data_selection/DictOptionDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response wrapper of the dictionary option list.
 */
class DictOptionListJsonVO : public JsonVO<oatpp::List<DictOptionDTO::Wrapper>>
{
    DTO_INIT(DictOptionListJsonVO, JsonVO<oatpp::List<DictOptionDTO::Wrapper>>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DICT_OPTION_VO_
