#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 14:25:00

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
#ifndef _CAROUSEL_LIST_VO_H_
#define _CAROUSEL_LIST_VO_H_

#include "../../dto/home/CarouselListItemDTO.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response of the home page carousel list.
 */
class CarouselListJsonVO : public JsonVO<CarouselListDTO::Wrapper>
{
	DTO_INIT(CarouselListJsonVO, JsonVO<CarouselListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CAROUSEL_LIST_VO_H_
