/*
 Copyright Zero One Star. All rights reserved.

 @Author: Andy
 @Date: 2026/11/25 23:55:00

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
#include "CarCostTabulationDAO.h"
#include "CarCostTabulationMapper.h"
#include "CarCostTabulationDetailMapper.h"

std::string CarCostTabulationDAO::buildCondition(const CarCostTabulationQuery::Wrapper& query, SqlParams& params)
{
    std::stringstream where;
    // module type and audit status are mandatory filters of the list page
    where << " WHERE t.module_type = ? AND t.audit_status = ?";
    SQLPARAMS_PUSH(params, "i", int32_t, query->moduleType.getValue(0));
    SQLPARAMS_PUSH(params, "i", int32_t, query->auditStatus.getValue(0));

    // driverId = 0 means "not filtered by driver"
    const int64_t driverId = query->driverId.getValue(0);
    if (driverId > 0)
    {
        where << " AND t.driver_id = ?";
        SQLPARAMS_PUSH(params, "ll", int64_t, driverId);
    }

    // costType tab: 10 cash / 20 oil card / 30 ETC / 40 urea
    const int32_t costType = query->costType.getValue(0);
    if (costType > 0)
    {
        where << " AND c.cost_type = ?";
        SQLPARAMS_PUSH(params, "i", int32_t, costType);
    }

    // vehicle picker: 0 means "not filtered by vehicle"
    const int64_t vehicleId = query->vehicleId.getValue(0);
    if (vehicleId > 0)
    {
        where << " AND t.vehicle_id = ?";
        SQLPARAMS_PUSH(params, "ll", int64_t, vehicleId);
    }

    // empty keyword disables the fuzzy search on waybill / vehicle number
    const std::string keywords = query->keywords.getValue("");
    if (!keywords.empty())
    {
        where << " AND (w.waybill_number LIKE CONCAT('%',?,'%') OR v.vehicle_number LIKE CONCAT('%',?,'%'))";
        SQLPARAMS_PUSH(params, "s", std::string, keywords);
        SQLPARAMS_PUSH(params, "s", std::string, keywords);
    }
    return where.str();
}

CarCostTabulationDAO::DetailJoin CarCostTabulationDAO::resolveDetail(int32_t moduleType)
{
    DetailJoin join;
    join.oilConsumption = "NULL";
    join.attachment = "m.attachment";
    switch (moduleType)
    {
    case 1:
        // t_oa_cost_apply has no attachment column
        join.from = " LEFT JOIN t_oa_cost_apply m ON m.apply_id = t.module_id";
        join.attachment = "NULL";
        break;
    case 2:
        join.from = " LEFT JOIN t_car_cost_oil_card_receive m ON m.oil_card_receive_id = t.module_id";
        break;
    case 4:
        // only the oil pay detail stores the fuel consumption
        join.from = " LEFT JOIN t_car_cost_oil_pay m ON m.oil_pay_id = t.module_id";
        join.oilConsumption = "m.oil_consumption";
        break;
    case 5:
        join.from = " LEFT JOIN t_car_cost_etc_pay m ON m.etc_pay_id = t.module_id";
        break;
    case 6:
        join.from = " LEFT JOIN t_car_cost_urea_pay m ON m.urea_pay_id = t.module_id";
        break;
    case 3:
    default:
        join.from = " LEFT JOIN t_car_cost_cash_pay m ON m.cash_pay_id = t.module_id";
        break;
    }
    return join;
}

uint64_t CarCostTabulationDAO::count(const CarCostTabulationQuery::Wrapper& query)
{
    SqlParams params;
    // join the tables referenced by the optional filters and the keyword search
    std::string sql =
        "SELECT COUNT(*) FROM t_car_cost_tabulation t"
        " LEFT JOIN t_waybill w ON w.waybill_id = t.waybill_id"
        " LEFT JOIN t_vehicle v ON v.vehicle_id = t.vehicle_id"
        " LEFT JOIN t_car_cost_category c ON c.category_id = t.category_id";
    sql += buildCondition(query, params);
    return sqlSession->executeQueryNumerical(sql, params);
}

std::list<CarCostTabulationListDO> CarCostTabulationDAO::selectWithPage(const CarCostTabulationQuery::Wrapper& query)
{
    const DetailJoin detail = resolveDetail(query->moduleType.getValue(0));
    SqlParams params;

    // explicit column list, no SELECT *
    std::string sql =
        "SELECT t.tabulation_id, t.waybill_id, w.waybill_number, t.module_id, t.module_type,"
        " t.amount, t.audit_status, t.audit_remark, t.driver_id, d.driver_name,"
        " t.vehicle_id, v.vehicle_number, t.category_id, c.category_name, c.cost_type,"
        " t.oil_card_id, oc.oil_card_no, w.container_number, t.create_time, ";
    sql += detail.oilConsumption + " AS oil_consumption, m.remark, " + detail.attachment + " AS attachment";
    sql += " FROM t_car_cost_tabulation t";
    sql += " LEFT JOIN t_waybill w ON w.waybill_id = t.waybill_id";
    sql += " LEFT JOIN t_driver d ON d.driver_id = t.driver_id";
    sql += " LEFT JOIN t_vehicle v ON v.vehicle_id = t.vehicle_id";
    sql += " LEFT JOIN t_car_cost_category c ON c.category_id = t.category_id";
    sql += " LEFT JOIN t_oil_card oc ON oc.oil_card_id = t.oil_card_id";
    sql += detail.from;
    sql += buildCondition(query, params);
    // stable ordering so that paging never repeats or skips rows
    sql += " ORDER BY t.create_time DESC, t.tabulation_id DESC";

    // paging values are normalized by the controller, so the concatenation is numeric only
    const uint64_t pageSize = query->pageSize.getValue(10);
    const uint64_t pageIndex = query->pageIndex.getValue(1);
    const uint64_t offset = (pageIndex - 1) * pageSize;
    sql += " LIMIT " + std::to_string(offset) + "," + std::to_string(pageSize);

    return sqlSession->executeQuery<CarCostTabulationListDO>(sql, CarCostTabulationMapper(), params);
}

void CarCostTabulationDAO::resolveDetailTable(int32_t moduleType, std::string& table, std::string& keyColumn)
{
    switch (moduleType)
    {
    case 1:
        table = "t_oa_cost_apply";
        keyColumn = "apply_id";
        break;
    case 2:
        table = "t_car_cost_oil_card_receive";
        keyColumn = "oil_card_receive_id";
        break;
    case 4:
        table = "t_car_cost_oil_pay";
        keyColumn = "oil_pay_id";
        break;
    case 5:
        table = "t_car_cost_etc_pay";
        keyColumn = "etc_pay_id";
        break;
    case 6:
        table = "t_car_cost_urea_pay";
        keyColumn = "urea_pay_id";
        break;
    case 3:
    default:
        table = "t_car_cost_cash_pay";
        keyColumn = "cash_pay_id";
        break;
    }
}

std::list<CarCostTabulationDetailDO> CarCostTabulationDAO::selectDetail(int64_t moduleId, int32_t moduleType)
{
    const DetailJoin detail = resolveDetail(moduleType);
    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", int64_t, moduleId);
    SQLPARAMS_PUSH(params, "i", int32_t, moduleType);

    // explicit column list, no SELECT *; aliases match CarCostTabulationDetailMapper
    std::string sql =
        "SELECT t.tabulation_id, t.module_id, t.module_type, t.waybill_id, w.waybill_number,"
        " o.order_no, w.route_name, w.container_number, w.load_time, w.business_date,"
        " t.driver_id, d.driver_name, t.vehicle_id, v.vehicle_number, v.shorthand AS short_name,"
        " t.category_id, c.category_name, c.cost_type, c.pay_mode,"
        " t.oil_card_id, oc.oil_card_no, oc.fuel_type, ";
    sql += detail.oilConsumption + " AS oil_consumption, ";
    sql += "t.amount, t.audit_status, t.audit_remark, m.remark, " + detail.attachment + " AS attachment, ";
    sql += "t.create_time";
    sql += " FROM t_car_cost_tabulation t";
    sql += " LEFT JOIN t_waybill w ON w.waybill_id = t.waybill_id";
    sql += " LEFT JOIN t_order o ON o.order_id = w.order_id";
    sql += " LEFT JOIN t_driver d ON d.driver_id = t.driver_id";
    sql += " LEFT JOIN t_vehicle v ON v.vehicle_id = t.vehicle_id";
    sql += " LEFT JOIN t_car_cost_category c ON c.category_id = t.category_id";
    sql += " LEFT JOIN t_oil_card oc ON oc.oil_card_id = t.oil_card_id";
    sql += detail.from;
    sql += " WHERE t.module_id = ? AND t.module_type = ?";
    // a module key is expected to be unique; keep ordering stable just in case
    sql += " ORDER BY t.tabulation_id DESC LIMIT 1";

    return sqlSession->executeQuery<CarCostTabulationDetailDO>(sql, CarCostTabulationDetailMapper(), params);
}

// Minimal read model used only by the audit transaction to resolve the detail key.
class AuditKeyDO : public BaseDO
{
public:
    // BaseDO has no default constructor; supply the table name explicitly.
    AuditKeyDO() : BaseDO("") {}
    MYSQL_SYNTHESIZE(int64_t, moduleId, ModuleId);
    MYSQL_SYNTHESIZE(int, moduleType, ModuleType);
};

class AuditKeyMapper : public Mapper<AuditKeyDO>
{
public:
    AuditKeyDO mapper(ResultSet* rs) const override
    {
        AuditKeyDO data;
        data.setModuleId(rs->getInt64("module_id"));
        data.setModuleType(rs->getInt("module_type"));
        return data;
    }
};

int CarCostTabulationDAO::audit(int64_t tabulationId, int32_t status, const std::string& remark)
{
    int result = 0;
    sqlSession->beginTransaction();
    try
    {
        // Resolve which detail table has to follow the tabulation row.
        SqlParams keyParams;
        SQLPARAMS_PUSH(keyParams, "ll", int64_t, tabulationId);
        const AuditKeyDO key = sqlSession->executeQueryOne<AuditKeyDO, AuditKeyMapper>(
            "SELECT module_id, module_type FROM t_car_cost_tabulation WHERE tabulation_id = ?",
            AuditKeyMapper(), keyParams);

        // MYSQL_SYNTHESIZE fields are shared_ptr; when the query returns no
        // row the mapper never runs and the pointers stay null. Dereferencing
        // them via getModuleId() would crash, so check the pointer first.
        if (key.getModuleIdPtr() && key.getModuleTypePtr() && key.getModuleId() > 0)
        {
            std::string detailTable;
            std::string detailKey;
            resolveDetailTable(key.getModuleType(), detailTable, detailKey);

            // The audit_status=1 guard makes only pending rows auditable and
            // prevents a concurrent second audit from succeeding.
            SqlParams mainParams;
            SQLPARAMS_PUSH(mainParams, "i", int32_t, status);
            SQLPARAMS_PUSH(mainParams, "s", std::string, remark);
            SQLPARAMS_PUSH(mainParams, "ll", int64_t, tabulationId);
            const std::string mainSql =
                "UPDATE t_car_cost_tabulation SET audit_status = ?, audit_remark = ?"
                " WHERE tabulation_id = ? AND audit_status = 1";
            const int rows = sqlSession->executeUpdate(mainSql, mainParams);

            // Only touch the detail row when the main update really happened,
            // so a rejected repeat audit never writes anything.
            if (rows > 0)
            {
                SqlParams detailParams;
                SQLPARAMS_PUSH(detailParams, "i", int32_t, status);
                SQLPARAMS_PUSH(detailParams, "s", std::string, remark);
                SQLPARAMS_PUSH(detailParams, "ll", int64_t, key.getModuleId());
                std::stringstream detailSql;
                detailSql << "UPDATE " << detailTable << " SET audit_status = ?, audit_remark = ?"
                          << " WHERE " << detailKey << " = ?";
                sqlSession->executeUpdate(detailSql.str(), detailParams);
                result = 1;
            }
        }
        sqlSession->commitTransaction();
    }
    catch (...)
    {
        sqlSession->rollbackTransaction();
        result = -1;
    }
    return result;
}
