/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/29 20:20:00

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
#ifndef _OIL_CARD_DAO_
#define _OIL_CARD_DAO_
#include "BaseDAO.h"
#include "domain/do/OilCardDO.h"

// t_oil_card 的查询 DAO，写入直接用 BaseDAO
class OilCardDAO : public BaseDAO
{
public:
	// 某个司机名下可用的卡，主卡副卡都算
	std::list<OilCardDO> selectByDriverId(int64_t driverId, int64_t enterpriseId);
	// 按主键取单条
	PtrOilCardDO selectById(int64_t oilCardId);
};

#endif // !_OIL_CARD_DAO_
