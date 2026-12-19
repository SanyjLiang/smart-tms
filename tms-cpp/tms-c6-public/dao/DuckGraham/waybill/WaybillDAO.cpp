#include "stdafx.h"
#include "WaybillDAO.h"

int WaybillDAO::updateSealNumber(long long waybillId, const std::string& leadSealNumber)
{
    string sql = "UPDATE t_waybill SET lead_seal_number = ? WHERE waybill_id = ?";
    return sqlSession->executeUpdate(sql, "%s%ll", leadSealNumber, waybillId);
}

bool WaybillDAO::existsById(long long waybillId)
{
    string sql = "SELECT COUNT(*) FROM t_waybill WHERE waybill_id = ?";
    return sqlSession->executeQueryNumerical(sql, "%ll", waybillId) > 0;
}
