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
#include "stdafx.h"
#include "OrderNumberDAO.h"

namespace
{
	// Only the two columns needed to identify the order are read
	class OrderNumberMapper : public Mapper<PtrOrderDO>
	{
	public:
		PtrOrderDO mapper(ResultSet* resultSet) const override
		{
			auto data = std::make_shared<OrderDO>();
			data->setOrderId(resultSet->getUInt64(1));
			data->setOrderNo(resultSet->getString(2));
			return data;
		}
	};
}

PtrOrderDO OrderNumberDAO::selectNoById(int64_t orderId)
{
	// The order number column of t_order is order_no, not order_number
	const std::string sql = "SELECT order_id,order_no FROM t_order WHERE order_id=?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, orderId);

	return sqlSession->executeQueryOne<PtrOrderDO>(sql, OrderNumberMapper(), params);
}