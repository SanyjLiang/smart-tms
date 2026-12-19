#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/29 17:31:12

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
#include "domain/do/oil_card/OilCardDO.h"

/**
 * Data access of table t_oil_card.
 * Only the query method is extended here, insert / update are inherited.
 */
class OilCardDAO : public BaseDAO
{
public:
	/**
	 * Query one oil card by primary key, deleted cards are excluded.
	 */
	PtrOilCardDO selectById(uint64_t oilCardId);
};
#endif // !_OIL_CARD_DAO_
