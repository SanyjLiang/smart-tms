#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: youlong
 @Date: 2026/11/30 20:00:00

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
#ifndef _AREA_SERVICE_
#define _AREA_SERVICE_
#include <string>
#include <list>
#include "domain/vo/youlong/GetAreaChildrenVO.h"

/**
 * Area business implementation.
 */
class AreaService
{
public:
	// Query all direct children of the given parent area code.
	// Returns nullptr when the parent code is invalid.
	std::list<AreaDTO::Wrapper> queryChildren(const std::string& parentCode);
};
#endif // !_AREA_SERVICE_