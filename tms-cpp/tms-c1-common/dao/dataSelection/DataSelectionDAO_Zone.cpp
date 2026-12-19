/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
 @Date: 2026/11/26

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
#include "DataSelectionDAO_Zone.h"
#include "DataSelectionMapper_Zone.h"
#include <memory>

namespace {
std::string containsPattern(const std::string& text)
{
    std::string pattern = "%";
    for (char character : text) {
        if (character == '%' || character == '_' || character == '!') pattern += '!';
        pattern += character;
    }
    return pattern + '%';
}
// Reuse the framework connection and binders while preserving query exceptions.
// SqlSession::executeQuery currently logs errors and returns an empty list.
template<class T, class M>
std::list<T> queryRows(SqlSession* session, const std::string& sql,
    const SqlParams& params, const M& mapper)
{
    auto connection = session->getConnection();
    if (!connection) throw std::runtime_error("Database connection unavailable");
    std::unique_ptr<sql::PreparedStatement> statement(connection->prepareStatement(sql));
    SQL_ARG_EXEC_3(params, statement);
    std::unique_ptr<ResultSet> result(statement->executeQuery());
    std::list<T> rows;
    while (result->next()) rows.push_back(mapper.mapper(result.get()));
    return rows;
}
}

std::list<PtrDictValueDO> DataSelectionDAO_Zone::selectDictionary(
    const std::string& dictKeyCode, const std::string& keyword)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, dictKeyCode);
    std::string sql =
        "SELECT v.dict_value_id,v.value_code,v.value_name,v.sort "
        "FROM t_dict_value v INNER JOIN t_dict_key k ON k.dict_key_id=v.dict_key_id "
        "WHERE k.key_code=? AND k.deleted_flag=0 AND v.deleted_flag=0 ";
    if (!keyword.empty()) {
        sql += "AND v.value_name LIKE ? ESCAPE '!' ";
        SQLPARAMS_PUSH(params, "s", std::string, containsPattern(keyword));
    }
    sql += "ORDER BY v.sort,v.dict_value_id";
    return queryRows<PtrDictValueDO>(sqlSession, sql, params, ZoneDictionaryValueMapper());
}

bool DataSelectionDAO_Zone::areaExists(uint32_t areaCode)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ui", uint32_t, areaCode);
    return !queryRows<uint64_t>(sqlSession,
        "SELECT area_code FROM t_area WHERE area_code=? LIMIT 1",
        params, ZoneSelectionCountMapper()).empty();
}

std::list<DataSelectionDAO_Zone::AreaSelection> DataSelectionDAO_Zone::selectAreaChildren(
    uint32_t parentCode, const std::string& areaName)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ui", uint32_t, parentCode);
    std::string sql = "SELECT a.area_code,a.area_name,"
        "(SELECT COUNT(*) FROM t_area c WHERE c.parent_code=a.area_code) AS sub_count "
        "FROM t_area a WHERE a.parent_code=?";
    if (!areaName.empty()) {
        sql += " AND a.area_name LIKE ? ESCAPE '!'";
        SQLPARAMS_PUSH(params, "s", std::string, containsPattern(areaName));
    }
    sql += " ORDER BY a.area_code";
    return queryRows<AreaSelection>(sqlSession, sql, params, ZoneAreaNameMapper());
}

std::string DataSelectionDAO_Zone::shipperCondition(const ShipperNameQuery::Wrapper& query,
    int64_t enterpriseId, int32_t approvedStatus, SqlParams& params)
{
    std::string condition = " WHERE enterprise_id=? AND deleted_flag=0 "
        "AND disable_flag=0 AND audit_status=?";
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
    SQLPARAMS_PUSH(params, "i", int32_t, approvedStatus);
    if (query->consignor && !query->consignor->empty()) {
        condition += " AND consignor LIKE ? ESCAPE '!'";
        SQLPARAMS_PUSH(params, "s", std::string, containsPattern(query->consignor.getValue("")));
    }
    return condition;
}

uint64_t DataSelectionDAO_Zone::countShippers(const ShipperNameQuery::Wrapper& query,
    int64_t enterpriseId, int32_t approvedStatus)
{
    SqlParams params;
    const auto condition = shipperCondition(query, enterpriseId, approvedStatus, params);
    const auto rows = queryRows<uint64_t>(sqlSession, "SELECT COUNT(*) FROM t_shipper" + condition,
        params, ZoneSelectionCountMapper());
    if (rows.empty()) throw std::runtime_error("Missing shipper count result");
    return rows.front();
}

std::list<PtrShipperDO> DataSelectionDAO_Zone::selectShippers(const ShipperNameQuery::Wrapper& query,
    int64_t enterpriseId, int32_t approvedStatus, uint64_t offset)
{
    SqlParams params;
    const auto condition = shipperCondition(query, enterpriseId, approvedStatus, params);
    SQLPARAMS_PUSH(params, "ull", uint64_t, offset);
    SQLPARAMS_PUSH(params, "ull", uint64_t, query->pageSize.getValue(10));
    return queryRows<PtrShipperDO>(sqlSession,
        "SELECT shipper_id,consignor FROM t_shipper" + condition +
        " ORDER BY shipper_id LIMIT ?,?", params, ZoneShipperNameMapper());
}
