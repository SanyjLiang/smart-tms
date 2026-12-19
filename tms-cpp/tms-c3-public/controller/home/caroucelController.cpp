/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:54:02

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
#include "stdafx.h"
#include "caroucelController.h"
#include "../../service/caroucelService.h"
caroucelListJsonVO::Wrapper caroucelController::execQueryAll(const caroucelQuery::Wrapper& query, const PayloadDTO& payload)
{
	// 轮播图类型（可选参数，未传时默认 1：平台端）
	const int32_t type = query->type ? *(query->type) : 1;
	auto jvo = caroucelListJsonVO::createShared();
	//类型非法
	if (type <= 0) {
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}
	//查询数据
	auto result = caroucelService().listAll(query,payload);
	//响应结果
	jvo->success(result);
	return jvo;
}
