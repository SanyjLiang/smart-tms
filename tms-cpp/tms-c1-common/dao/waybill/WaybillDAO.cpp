#include "stdafx.h"
#include "WaybillDAO.h"
#include "WaybillMapper.h"

#include <memory>
#include <stdexcept>

PtrWaybillDO WaybillDAO::selectByNumber(const std::string& waybillNumber)
{
    const std::string sql =
        "SELECT waybill_id, waybill_number, lead_seal_number "
        "FROM t_waybill WHERE waybill_number = ?";

    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, waybillNumber);

    return sqlSession->executeQueryOne<PtrWaybillDO>(
        sql, PtrWaybillMapper(), params);
}

PtrWaybillDO WaybillDAO::selectByIdForUpdate(std::int64_t waybillId)
{
    const std::string sql =
        "SELECT waybill_id, waybill_number, lead_seal_number "
        "FROM t_waybill WHERE waybill_id = ? FOR UPDATE";

    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", std::int64_t, waybillId);

    return sqlSession->executeQueryOne<PtrWaybillDO>(
        sql, PtrWaybillMapper(), params);
}

std::optional<WaybillLogDictionaryValue> WaybillDAO::selectLogDictionaryValue(
    const std::string& keyCode, const std::string& valueName)
{
    const std::string sql =
        "SELECT v.value_code, v.value_name "
        "FROM t_dict_value v INNER JOIN t_dict_key k ON k.dict_key_id = v.dict_key_id "
        "WHERE k.key_code = ? AND v.value_name = ? AND k.deleted_flag = 0 AND v.deleted_flag = 0 "
        "LIMIT 2";

    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, keyCode);
    SQLPARAMS_PUSH(params, "s", std::string, valueName);

    auto* connection = sqlSession->getConnection();
    if (!connection) {
        throw std::runtime_error("Database connection unavailable.");
    }

    std::unique_ptr<sql::PreparedStatement> statement(connection->prepareStatement(sql));
    SQL_ARG_EXEC_3(params, statement);
    std::unique_ptr<ResultSet> rows(statement->executeQuery());
    if (!rows->next()) {
        return std::nullopt;
    }

    WaybillLogDictionaryValue value{
        rows->getString("value_code").asStdString(),
        rows->getString("value_name").asStdString()
    };
    if (rows->next()) {
        throw std::runtime_error("Multiple active dictionary entries: " + keyCode + "/" + valueName);
    }
    return value;
}

int WaybillDAO::updateLeadSeal(
    std::int64_t waybillId,
    const std::string& leadSealNumber,
    const std::string& updateTime)
{
    const std::string sql =
        "UPDATE t_waybill SET lead_seal_number = ?, update_time = ? "
        "WHERE waybill_id = ?";

    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, leadSealNumber);
    SQLPARAMS_PUSH(params, "s", std::string, updateTime);
    SQLPARAMS_PUSH(params, "ll", std::int64_t, waybillId);

    return sqlSession->executeUpdate(sql, params);
}