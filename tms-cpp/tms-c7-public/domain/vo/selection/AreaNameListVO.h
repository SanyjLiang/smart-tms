#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/25 22:50:00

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
#ifndef _AREA_NAME_LIST_VO_
#define _AREA_NAME_LIST_VO_

#include "../../GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "../../dto/selection/AreaNameDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * JSON response VO for child area name list selection.
 */
class AreaNameListVO : public ListJsonVO<AreaNameDTO::Wrapper>
{
	DTO_INIT(AreaNameListVO, ListJsonVO<AreaNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_AREA_NAME_LIST_VO_
