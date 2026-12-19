#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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

#include <cstdint>
#include <list>
#include <map>
#include <string>
#include <vector>

#include "BaseDAO.h"
#include "domain/do/order/BusinessTypeDO.h"
#include "domain/do/order/CabinetTypeDO.h"
#include "domain/do/order/GoodsDO.h"
#include "domain/do/order/OrderDO.h"

struct OrderListFilter
{
	std::string keyword;
	std::vector<std::int32_t> transportTypes;
	std::vector<std::int32_t> statuses;
	std::string createdDate;
};

struct OrderListRow
{
	OrderDO order;
	std::string shipperShortName;
	std::string dispatcherName;
};

template<class Row>
struct OrderLookupPage
{
	std::uint64_t total = 0;
	std::list<Row> rows;
};

class OrderLookupDAO : public BaseDAO
{
public:
	OrderLookupDAO();

	std::list<BusinessTypeDO> listBusinessTypes(std::int64_t enterpriseId);
	std::list<CabinetTypeDO> listCabinetTypes(std::int64_t enterpriseId);
	OrderLookupPage<GoodsDO> listGoods(std::int64_t enterpriseId, const std::string& keyword,
		std::uint64_t pageIndex, std::uint64_t pageSize);
	OrderLookupPage<OrderListRow> listOrders(std::int64_t enterpriseId, const OrderListFilter& filter,
		std::uint64_t pageIndex, std::uint64_t pageSize);
	std::map<std::string, std::string> listOrderStatusNames();

private:
	sql::Connection& connection();
};
