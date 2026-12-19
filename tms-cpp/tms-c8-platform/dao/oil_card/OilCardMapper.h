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
#ifndef _OIL_CARD_MAPPER_
#define _OIL_CARD_MAPPER_
#include "Mapper.h"
#include "domain/do/oil_card/OilCardDO.h"

class OilCardMapper : public Mapper<PtrOilCardDO>
{
public:
	PtrOilCardDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<OilCardDO>();
		data->setOilCardId(resultSet->getUInt64("oil_card_id"));
		data->setOilCardNo(resultSet->getString("oil_card_no"));
		if (!resultSet->isNull("enterprise_id"))
			data->setEnterpriseId(resultSet->getUInt64("enterprise_id"));
		data->setMasterOilCardId(resultSet->getUInt64("master_oil_card_id"));
		data->setBalance(resultSet->getDouble("balance"));
		data->setPreRechargeAmount(resultSet->getDouble("pre_recharge_amount"));
		data->setDisabledFlag(resultSet->getInt("disabled_flag"));
		data->setDeletedFlag(resultSet->getInt("deleted_flag"));
		return data;
	}
};
#endif // !_OIL_CARD_MAPPER_
