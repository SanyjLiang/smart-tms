#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: t
 @Date: 2026/11/25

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
#ifndef _AREA_CHILDREN_VO_
#define _AREA_CHILDREN_VO_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/common/dataselection/AreaDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Json response of the child area list.
 *
 * The data of the response is a plain array, because the children of
 * one parent area are always a short list and the mobile picker shows
 * all of them in one scroll column, a page is not needed.
 */
class AreaChildrenJsonVO : public ListJsonVO<AreaDTO::Wrapper>
{
	DTO_INIT(AreaChildrenJsonVO, ListJsonVO<AreaDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_AREA_CHILDREN_VO_
