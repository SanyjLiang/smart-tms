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
#ifndef _OIL_CARD_MAPPER_
#define _OIL_CARD_MAPPER_
#include "Mapper.h"
#include "domain/do/OilCardDO.h"

// 把 t_oil_card 的一行映射成 OilCardDO，只取下拉要用的列
class OilCardMapper : public Mapper<OilCardDO>
{
public:
	OilCardDO mapper(ResultSet* resultSet) const override
	{
		OilCardDO data;
		data.setOilCardId(resultSet->getUInt64("oil_card_id"));
		data.setOilCardNo(resultSet->getString("oil_card_no"));
		return data;
	}
};

// 同样的映射，返回 shared_ptr
class PtrOilCardMapper : public Mapper<PtrOilCardDO>
{
public:
	PtrOilCardDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<OilCardDO>();
		data->setOilCardId(resultSet->getUInt64("oil_card_id"));
		data->setOilCardNo(resultSet->getString("oil_card_no"));
		return data;
	}
};

#endif // !_OIL_CARD_MAPPER_
