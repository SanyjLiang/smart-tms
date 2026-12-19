/*
 Copyright Zero One Star. All rights reserved.

 @Author: H-DEAL
 @Date: 2026/11/29 10:00:00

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
#include "CashExpenseDAO.h"
#include "CashExpenseMapper.h"
#include "CarCostCategoryMapper.h"

std::string CashExpenseDAO::queryConditionBuilder(const CashExpenseQuery::Wrapper& query, SqlParams& params)
{
    std::stringstream sqlCondition;
    sqlCondition << " WHERE t.module_type = 3";
    if (query->waybillId && !query->waybillId->empty()) {
        sqlCondition << " AND t.waybill_id = ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->waybillId.getValue(""));
    }
    if (query->driverId && !query->driverId->empty()) {
        sqlCondition << " AND t.driver_id = ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->driverId.getValue(""));
    }
    if (query->vehicleId && !query->vehicleId->empty()) {
        sqlCondition << " AND t.vehicle_id = ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->vehicleId.getValue(""));
    }
    if (query->costCategoryId && !query->costCategoryId->empty()) {
        sqlCondition << " AND t.category_id = ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->costCategoryId.getValue(""));
    }
    if (query->auditStatus) {
        sqlCondition << " AND t.audit_status = ?";
        SQLPARAMS_PUSH(params, "i", int32_t, query->auditStatus.getValue(0));
    }
    if (query->startDate && !query->startDate->empty()) {
        sqlCondition << " AND t.create_time >= ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->startDate.getValue(""));
    }
    if (query->endDate && !query->endDate->empty()) {
        sqlCondition << " AND t.create_time < DATE_ADD(?, INTERVAL 1 DAY)";
        SQLPARAMS_PUSH(params, "s", std::string, query->endDate.getValue(""));
    }
    return sqlCondition.str();
}

uint64_t CashExpenseDAO::count(const CashExpenseQuery::Wrapper& query)
{
    SqlParams params;
    std::string sql = "SELECT COUNT(*) FROM t_car_cost_tabulation t ";
    sql += queryConditionBuilder(query, params);
    return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrCashExpenseViewDO> CashExpenseDAO::selectWithPage(const CashExpenseQuery::Wrapper& query)
{
    SqlParams params;
    std::string sql =
        "SELECT t.tabulation_id, t.waybill_id, t.module_id, t.module_type, t.amount, "
        "t.audit_status, t.audit_remark, t.driver_id, t.vehicle_id, t.category_id, t.create_time, "
        "p.cash_pay_id, p.remark, p.attachment, "
        "COALESCE(NULLIF(p.category_name, ''), c.category_name) AS category_name, "
        "p.create_time AS cost_time, COALESCE(d.driver_name, p.create_user_name) AS payee "
        "FROM t_car_cost_tabulation t "
        "LEFT JOIN t_car_cost_cash_pay p ON p.cash_pay_id = t.module_id "
        "LEFT JOIN t_car_cost_category c ON c.category_id = t.category_id AND c.deleted_flag = 0 "
        "LEFT JOIN t_driver d ON d.driver_id = t.driver_id ";
    sql += queryConditionBuilder(query, params);
    sql += " ORDER BY t.create_time DESC, t.tabulation_id DESC";
    const uint64_t pageIndex = query->pageIndex.getValue(1);
    const uint64_t pageSize = query->pageSize.getValue(10);
    const uint64_t offset = (pageIndex - 1) * pageSize;
    sql += " LIMIT " + std::to_string(offset) + "," + std::to_string(pageSize);
    return sqlSession->executeQuery<PtrCashExpenseViewDO>(sql, CashExpenseMapper(), params);
}

PtrCashExpenseViewDO CashExpenseDAO::selectById(int64_t tabulationId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", int64_t, tabulationId);
    std::string sql =
        "SELECT t.tabulation_id, t.waybill_id, t.module_id, t.module_type, t.amount, "
        "t.audit_status, t.audit_remark, t.driver_id, t.vehicle_id, t.category_id, t.create_time, "
        "p.cash_pay_id, p.remark, p.attachment, "
        "COALESCE(NULLIF(p.category_name, ''), c.category_name) AS category_name, "
        "p.create_time AS cost_time, COALESCE(d.driver_name, p.create_user_name) AS payee "
        "FROM t_car_cost_tabulation t "
        "LEFT JOIN t_car_cost_cash_pay p ON p.cash_pay_id = t.module_id "
        "LEFT JOIN t_car_cost_category c ON c.category_id = t.category_id AND c.deleted_flag = 0 "
        "LEFT JOIN t_driver d ON d.driver_id = t.driver_id "
        "WHERE t.module_type = 3 AND t.tabulation_id = ?";
    return sqlSession->executeQueryOne<PtrCashExpenseViewDO>(sql, CashExpenseMapper(), params);
}

int64_t CashExpenseDAO::selectTabulationIdByCashPayId(int64_t cashPayId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", int64_t, cashPayId);
    std::string sql =
        "SELECT tabulation_id FROM t_car_cost_tabulation "
        "WHERE module_type = 3 AND module_id = ? LIMIT 1";
    return static_cast<int64_t>(sqlSession->executeQueryNumerical(sql, params));
}

PtrCarCostCategoryDO CashExpenseDAO::selectCategoryById(int64_t categoryId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", int64_t, categoryId);
    std::string sql =
        "SELECT category_id, cost_type, category_name, pay_mode, sort, deleted_flag, create_time, update_time "
        "FROM t_car_cost_category WHERE category_id = ? AND deleted_flag = 0";
    return sqlSession->executeQueryOne<PtrCarCostCategoryDO>(sql, CarCostCategoryMapper(), params);
}
