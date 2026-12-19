#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:35:00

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
#ifndef _PIC_DAO_H_
#define _PIC_DAO_H_

#include "BaseDAO.h"
#include "domain/do/home/PicDO.h"
#include <cstdint>

/**
 * Data access of the picture table t_pic.
 */
class PicDAO : public BaseDAO
{
public:
	// Select the enabled carousel pictures of one type, ordered by seq
	std::list<PtrPicDO> selectEnabledByType(int32_t type);
};

#endif // !_PIC_DAO_H_
