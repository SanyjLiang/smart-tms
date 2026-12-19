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
#ifndef _AREA_DAO_
#define _AREA_DAO_
#include <cstdint>
#include <list>
#include <string>
#include <memory>
#include "BaseDAO.h"
#include "../../domain/do/youlong/AreaDO.h"

/**
 * Database access object for t_area.
 */
class AreaDAO : public BaseDAO
{
public:
	// Query all direct children of the given parent area code.
	// parentCode 0 means top level (province).
	std::list<PtrAreaDO> selectByParentCode(const std::string& parentCode);
};
#endif // !_AREA_DAO_