#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/29 21:50:00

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
#ifndef _BRACKET_SERVICE_
#define _BRACKET_SERVICE_
#include "domain/dto/wan/BracketDTO.h"
#include "domain/dto/PayloadDTO.h"
#include <cstdint>

/**
 * 挂车（托架）业务逻辑
 */
class BracketService
{
public:
	// 按主键查询详情，记录不存在或已删除时返回 nullptr
	BracketDTO::Wrapper getById(int64_t bracketId);
	// 新增挂车，返回新主键，失败返回 0
	int64_t saveData(const BracketAddDTO::Wrapper& dto, const PayloadDTO& payload);
	// 修改挂车，返回是否成功
	bool updateData(const BracketDTO::Wrapper& dto, const PayloadDTO& payload);
};
#endif // !_BRACKET_SERVICE_
