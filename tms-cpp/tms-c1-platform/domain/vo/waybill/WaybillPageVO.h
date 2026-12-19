#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c1-platform waybill group
 @Date: 2026/11/21 20:05:00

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

#ifndef _WAYBILLPAGEVO_H_
#define _WAYBILLPAGEVO_H_

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"
#include "../../dto/waybill/WaybillListDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 运单分页数据对象。
 */
class WaybillPageDTO : public PageDTO<WaybillListDTO::Wrapper>
{
	DTO_INIT(WaybillPageDTO, PageDTO<WaybillListDTO::Wrapper>);
public:
	/**
	 * 无参构造给定初始值，作为Swagger响应示例值。
	 */
	WaybillPageDTO() {
		this->pageIndex = 1;
		this->pageSize = 10;
		this->total = v_int64(0);
		this->pages = v_int64(0);
		this->rows = {};
	}
};

/**
 * 获取运单列表（条件+分页）的响应VO。
 */
class WaybillPageJsonVO : public JsonVO<WaybillPageDTO::Wrapper>
{
	DTO_INIT(WaybillPageJsonVO, JsonVO<WaybillPageDTO::Wrapper>);
public:
	/**
	 * 无参构造给定初始值，作为Swagger响应示例值。
	 */
	WaybillPageJsonVO() {
		this->code = 10000;
		this->message = "success";
		this->data = WaybillPageDTO::createShared();
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILLPAGEVO_H_
