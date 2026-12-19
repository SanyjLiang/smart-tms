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
#ifndef _OIL_CARD_SERVICE_
#define _OIL_CARD_SERVICE_
#include "domain/query/data_selection/OilCardQuery.h"
#include "domain/dto/data_selection/OilCardDTO.h"

// 司机油卡下拉的业务逻辑
class OilCardService
{
public:
	// 查该司机名下的油卡，主卡副卡都返回，不分页
	oatpp::List<OilCardNameDTO::Wrapper> listByDriver(const OilCardQuery::Wrapper& query, int64_t enterpriseId);
};

#endif // !_OIL_CARD_SERVICE_
