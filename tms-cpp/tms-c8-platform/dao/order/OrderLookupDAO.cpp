/*
 Copyright Zero One Star. All rights reserved.

 @Author: KLK-code
 @Date: 2026/11/20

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
#include "OrderLookupDAO.h"

#include <stdexcept>

namespace
{
template<class Row>
class OrderLookupMapper final : public Mapper<Row>
{
public:
	using Reader = Row (*)(sql::ResultSet&);

	explicit OrderLookupMapper(Reader reader) : reader(reader) {}

	Row mapper(sql::ResultSet* result) const override
	{
		return reader(*result);
	}

private:
	Reader reader;
};

// Use the pooled connection directly so a database failure cannot be returned as an empty result.
std::unique_ptr<sql::PreparedStatement> prepareQuery(sql::Connection& connection,
	const std::string& query, const SqlParams& params)
{
	std::unique_ptr<sql::PreparedStatement> statement(connection.prepareStatement(query));
	SQL_ARG_EXEC_3(params, statement);
	return statement;
}

template<class Row>
std::list<Row> selectRows(sql::Connection& connection, const std::string& query,
	const SqlParams& params, const Mapper<Row>& mapper)
{
	auto statement = prepareQuery(connection, query, params);
	std::unique_ptr<sql::ResultSet> result(statement->executeQuery());
	std::list<Row> rows;
	while (result->next())
	{
		rows.push_back(mapper.mapper(result.get()));
	}
	return rows;
}

template<class Row>
OrderLookupPage<Row> selectPage(sql::Connection& connection, const std::string& countQuery,
	const std::string& rowQuery, const SqlParams& params, std::uint64_t pageIndex,
	std::uint64_t pageSize, const Mapper<Row>& mapper)
{
	std::unique_ptr<sql::Statement> transaction(connection.createStatement());
	transaction->execute("SET TRANSACTION ISOLATION LEVEL REPEATABLE READ");
	transaction->execute("START TRANSACTION WITH CONSISTENT SNAPSHOT, READ ONLY");
	try
	{
		OrderLookupPage<Row> page;
		{
			auto statement = prepareQuery(connection, countQuery, params);
			std::unique_ptr<sql::ResultSet> result(statement->executeQuery());
			if (!result->next())
			{
				throw std::runtime_error("Order lookup count did not return a result");
			}
			page.total = result->getUInt64(1);
		}

		// Compare before multiplying so very large page indices still produce an empty page.
		if (page.total > 0 && pageIndex - 1 <= (page.total - 1) / pageSize)
		{
			auto pageParams = params;
			SQLPARAMS_PUSH(pageParams, "ull", std::uint64_t, pageSize);
			SQLPARAMS_PUSH(pageParams, "ull", std::uint64_t, (pageIndex - 1) * pageSize);
			page.rows = selectRows(connection, rowQuery + " LIMIT ? OFFSET ?", pageParams, mapper);
		}
		transaction->execute("COMMIT");
		return page;
	}
	catch (...)
	{
		try
		{
			transaction->execute("ROLLBACK");
		}
		catch (const sql::SQLException&)
		{
			// Preserve the original database error if the connection has already failed.
		}
		throw;
	}
}

std::string containsPattern(const std::string& keyword)
{
	std::string pattern = "%";
	for (char ch : keyword)
	{
		if (ch == '!' || ch == '%' || ch == '_')
		{
			pattern += '!';
		}
		pattern += ch;
	}
	pattern += '%';
	return pattern;
}

void appendCodeCondition(std::string& conditions, SqlParams& params, const char* column,
	const std::vector<std::int32_t>& values)
{
	if (values.empty())
	{
		return;
	}
	conditions += " AND ";
	conditions += column;
	conditions += " IN (?";
	for (std::size_t i = 0; i < values.size(); ++i)
	{
		if (i > 0)
		{
			conditions += ", ?";
		}
		SQLPARAMS_PUSH(params, "i", std::int32_t, values[i]);
	}
	conditions += ')';
}
}

OrderLookupDAO::OrderLookupDAO()
{
	std::unique_ptr<sql::Statement> statement(connection().createStatement());
	statement->execute("SET NAMES utf8mb4");
}

sql::Connection& OrderLookupDAO::connection()
{
	auto* conn = getSqlSession()->getConnection();
	if (conn == nullptr)
	{
		throw std::runtime_error("No database connection for order lookup");
	}
	return *conn;
}

std::list<BusinessTypeDO> OrderLookupDAO::listBusinessTypes(std::int64_t enterpriseId)
{
	const char* query =
		"SELECT business_type_id, business_type_name FROM t_material_business_type "
		"WHERE enterprise_id = ? AND disabled_flag = 0 AND deleted_flag = 0 "
		"ORDER BY default_flag DESC, business_type_name, business_type_id";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", std::int64_t, enterpriseId);
	const OrderLookupMapper<BusinessTypeDO> mapper([](sql::ResultSet& row)
	{
		BusinessTypeDO item;
		item.setBusinessTypeId(row.getUInt64(1));
		item.setBusinessTypeName(row.getString(2).asStdString());
		return item;
	});
	return selectRows(connection(), query, params, mapper);
}

std::list<CabinetTypeDO> OrderLookupDAO::listCabinetTypes(std::int64_t enterpriseId)
{
	const char* query =
		"SELECT cabinet_id, cabinet_name FROM t_material_cabinet "
		"WHERE enterprise_id = ? AND disabled_flag = 0 AND deleted_flag = 0 "
		"ORDER BY default_flag DESC, cabinet_name, cabinet_id";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", std::int64_t, enterpriseId);
	const OrderLookupMapper<CabinetTypeDO> mapper([](sql::ResultSet& row)
	{
		CabinetTypeDO item;
		item.setCabinetId(row.getUInt64(1));
		item.setCabinetName(row.getString(2).asStdString());
		return item;
	});
	return selectRows(connection(), query, params, mapper);
}

OrderLookupPage<GoodsDO> OrderLookupDAO::listGoods(std::int64_t enterpriseId,
	const std::string& keyword, std::uint64_t pageIndex, std::uint64_t pageSize)
{
	std::string conditions = " FROM t_material_goods WHERE enterprise_id = ? AND deleted_flag = 0";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", std::int64_t, enterpriseId);
	if (!keyword.empty())
	{
		conditions += " AND goods_name LIKE ? ESCAPE '!'";
		SQLPARAMS_PUSH(params, "s", std::string, containsPattern(keyword));
	}

	const OrderLookupMapper<GoodsDO> mapper([](sql::ResultSet& row)
	{
		GoodsDO item;
		item.setGoodsId(row.getUInt64(1));
		item.setGoodsName(row.getString(2).asStdString());
		item.setGoodsType(row.getString(3).asStdString());
		return item;
	});
	return selectPage(connection(), "SELECT COUNT(*)" + conditions,
		"SELECT goods_id, goods_name, goods_type" + conditions + " ORDER BY sort, goods_id",
		params, pageIndex, pageSize, mapper);
}

OrderLookupPage<OrderListRow> OrderLookupDAO::listOrders(std::int64_t enterpriseId,
	const OrderListFilter& filter, std::uint64_t pageIndex, std::uint64_t pageSize)
{
	const std::string from =
		" FROM t_order o LEFT JOIN t_shipper s "
		"ON s.shipper_id = o.shipper_id AND s.enterprise_id = o.enterprise_id";
	std::string conditions = " WHERE o.enterprise_id = ? AND o.deleted_flag = 0";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", std::int64_t, enterpriseId);
	if (!filter.keyword.empty())
	{
		conditions += " AND (o.order_no LIKE ? ESCAPE '!' OR s.short_name LIKE ? ESCAPE '!')";
		const auto pattern = containsPattern(filter.keyword);
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
	}
	appendCodeCondition(conditions, params, "o.business_type_code", filter.transportTypes);
	appendCodeCondition(conditions, params, "o.status", filter.statuses);
	if (!filter.createdDate.empty())
	{
		conditions += " AND o.create_time BETWEEN ? AND ?";
		SQLPARAMS_PUSH(params, "s", std::string, filter.createdDate + " 00:00:00");
		SQLPARAMS_PUSH(params, "s", std::string, filter.createdDate + " 23:59:59");
	}

	const OrderLookupMapper<OrderListRow> mapper([](sql::ResultSet& row)
	{
		OrderListRow item;
		item.order.setOrderId(row.getUInt64(1));
		item.order.setOrderNo(row.getString(2).asStdString());
		item.order.setStatus(row.getInt(3));
		if (!row.isNull(4))
		{
			item.order.setLoadTime(row.getString(4).asStdString());
		}
		if (!row.isNull(5))
		{
			item.order.setUnloadTime(row.getString(5).asStdString());
		}
		item.shipperShortName = row.getString(6).asStdString();
		item.dispatcherName = row.getString(7).asStdString();
		return item;
	});
	const auto rowQuery =
		"SELECT o.order_id, o.order_no, o.status, o.load_time, o.unload_time, "
		"COALESCE(s.short_name, ''), COALESCE(e.actual_name, '')" + from +
		" LEFT JOIN t_employee e ON e.employee_id = o.schedule_id AND e.enterprise_id = o.enterprise_id" +
		conditions + " ORDER BY o.create_time DESC, o.order_id DESC";
	return selectPage(connection(), "SELECT COUNT(*)" + from + conditions, rowQuery,
		params, pageIndex, pageSize, mapper);
}

std::map<std::string, std::string> OrderLookupDAO::listOrderStatusNames()
{
	const char* query =
		"SELECT v.value_code, v.value_name FROM t_dict_key k "
		"JOIN t_dict_value v ON v.dict_key_id = k.dict_key_id "
		"WHERE k.key_code = 'order_status' AND k.deleted_flag = 0 AND v.deleted_flag = 0 "
		"ORDER BY v.sort, v.dict_value_id";
	using Entry = std::pair<std::string, std::string>;
	const OrderLookupMapper<Entry> mapper([](sql::ResultSet& row)
	{
		return Entry(row.getString(1).asStdString(), row.getString(2).asStdString());
	});
	const auto rows = selectRows(connection(), query, {}, mapper);
	std::map<std::string, std::string> names;
	for (const auto& row : rows)
	{
		names.insert(row);
	}
	return names;
}
