#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:08:56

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
#ifndef _CAROUCEL_SERVICE_
#define _CAROUCEL_SERVICE_
#include "../domain/vo/home/caroucelVO.h"
#include "../domain/query/home/caroucelQuery.h"
#include "../domain/dto/home/caroucelDTO.h"

/**
 * 轮播图服务
 */
class caroucelService
{
public:
	// 查询所有数据
	caroucelListDTO::Wrapper listAll(const caroucelQuery::Wrapper& query, const PayloadDTO& payload);
};

#endif // !_CAROUCEL_SERVICE_

