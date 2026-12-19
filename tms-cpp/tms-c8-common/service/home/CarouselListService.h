#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:45:00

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
#ifndef _CAROUSEL_LIST_SERVICE_H_
#define _CAROUSEL_LIST_SERVICE_H_

#include "domain/query/home/CarouselListQuery.h"
#include "domain/dto/home/CarouselListItemDTO.h"

/**
 * Business logic of the mobile home page carousel list.
 */
class CarouselListService
{
public:
	// Query the enabled carousel pictures of the given type
	CarouselListDTO::Wrapper queryList(const CarouselListQuery::Wrapper& query);
};

#endif // !_CAROUSEL_LIST_SERVICE_H_
