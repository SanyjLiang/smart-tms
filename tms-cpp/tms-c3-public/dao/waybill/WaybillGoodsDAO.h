#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/29 14:30:00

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
#ifndef _WAYBILL_GOODS_DAO_
#define _WAYBILL_GOODS_DAO_

#include <cstdint>
#include <list>
#include "BaseDAO.h"
#include "../../domain/do/WaybillGoodsDO.h"

/**
 * Data access object of the waybill goods table.
 */
class WaybillGoodsDAO : public BaseDAO
{
public:
	// Query all goods rows of one waybill, ordered by primary key
	std::list<WaybillGoodsDO> selectByWaybillId(int64_t waybillId);
};

#endif // !_WAYBILL_GOODS_DAO_