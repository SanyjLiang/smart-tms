#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: youlong
 @Date: 2026/11/22 16:30:00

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
#ifndef _GET_AREA_CHILDREN_VO_
#define _GET_AREA_CHILDREN_VO_

#include "domain/dto/youlong/AreaDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * GetAreaChildrenJsonVO
 *
 * Response shape:
 * {
 *   "code": 10000,
 *   "message": "操作成功",
 *   "data": [ { "areaCode": 110100, "areaName": "北京市市辖区", ... } ]
 * }
 */
class GetAreaChildrenJsonVO : public JsonVO<oatpp::List<AreaDTO::Wrapper>>
{
	DTO_INIT(GetAreaChildrenJsonVO, JsonVO<oatpp::List<AreaDTO::Wrapper>>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_GET_AREA_CHILDREN_VO_