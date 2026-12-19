/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/24 17:35:59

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
#include "FlowInstanceDAO.h"
#include "FlowInstanceMapper.h"

#include <memory>
#include <stdexcept>

namespace {
    constexpr int32_t WAYBILL_APPROVAL = 1;
    constexpr int32_t OIL_CARD_RECHARGE_APPROVAL = 2;
    constexpr int32_t PAY_ORDER_APPROVAL = 3;
    constexpr int32_t RECEIVE_ORDER_APPROVAL = 4;

    constexpr char PENDING_FROM[] =
        " FROM t_flow_instance fi"
        " LEFT JOIN t_employee e ON e.employee_id = fi.initiator_id"
        " AND e.enterprise_id = fi.enterprise_id";

    class PendingApprovalMapper : public Mapper<PendingApprovalRow>
    {
    public:
        PendingApprovalRow mapper(ResultSet* resultSet) const override
        {
            return {
                FlowInstanceMapper().mapper(resultSet),
                resultSet->getString("initiator_name")
            };
        }
    };

    std::unique_ptr<sql::PreparedStatement> prepareQuery(
        SqlSession& session, const std::string& statement, const SqlParams& params)
    {
        auto* connection = session.getConnection();
        if (!connection)
        {
            throw std::runtime_error("Database connection is unavailable");
        }

        std::unique_ptr<sql::PreparedStatement> prepared(
            connection->prepareStatement(statement));
        SQL_ARG_EXEC_3(params, prepared);
        return prepared;
    }

void writeOne(SqlSession& session, const std::string& statement, const SqlParams& params)
{
    if (prepareQuery(session, statement, params)->executeUpdate() != 1)
    {
        throw std::runtime_error("Expected to update exactly one approval row");
    }
}
}

std::string FlowInstanceDAO::buildPendingCondition(
    const PendingApprovalQuery::Wrapper& query,
    int64_t enterpriseId, const std::string& employeeId, SqlParams& params)
{
    std::string condition =
        " WHERE fi.enterprise_id = ? AND fi.audit_status = 2 AND fi.finish_time IS NULL"
        " AND FIND_IN_SET(?, fi.current_handlers) > 0";
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
    SQLPARAMS_PUSH(params, "s", std::string, employeeId);

    const int32_t flowType = query->flowType.getValue(0);
    if (flowType != 0)
    {
        condition += " AND fi.flow_type = ?";
        SQLPARAMS_PUSH(params, "i", int32_t, flowType);
    }

    const std::string startDate = query->submitStartDate.getValue("");
    if (!startDate.empty())
    {
        condition += " AND fi.create_time >= ?";
        SQLPARAMS_PUSH(params, "s", std::string, startDate + " 00:00:00");
    }

    const std::string endDate = query->submitEndDate.getValue("");
    if (!endDate.empty())
    {
        condition += " AND fi.create_time <= ?";
        SQLPARAMS_PUSH(params, "s", std::string, endDate + " 23:59:59");
    }

    const std::string createDate = query->createDate.getValue("");
    if (!createDate.empty())
    {
        condition += " AND fi.create_time BETWEEN ? AND ?";
        SQLPARAMS_PUSH(params, "s", std::string, createDate + " 00:00:00");
        SQLPARAMS_PUSH(params, "s", std::string, createDate + " 23:59:59");
    }

    const std::string keyword = query->searchWord.getValue("");
    if (!keyword.empty())
    {
        condition +=
            " AND LOCATE(?, CONCAT_WS(' ',"
            " CONCAT(COALESCE(e.actual_name, ''), ?, CASE fi.flow_type"
            " WHEN 1 THEN ? WHEN 2 THEN ? WHEN 3 THEN ? WHEN 4 THEN ? ELSE fi.current_task_name END)";
        SQLPARAMS_PUSH(params, "s", std::string, keyword);
        for (const auto* key : {
            "flow-approval.submitted-by",
            "flow-approval.type-title.waybill", "flow-approval.type-title.oil-card",
            "flow-approval.type-title.payment", "flow-approval.type-title.receipt"})
        {
            SQLPARAMS_PUSH(params, "s", std::string, ZH_WORDS_GETTER(key));
        }

        // Match the card's first non-empty value for each label in display order.
        const auto handlerLabel = ZH_WORDS_GETTER("flow-approval.summary-label.current-handlers");
        std::string previousLabels = "BINARY ?";
        for (int field = 1; field <= 10; ++field)
        {
            const auto label = "fi.extend_field_name" + std::to_string(field);
            const auto value = "fi.extend_field" + std::to_string(field);
            condition += ", CASE WHEN OCTET_LENGTH(" + label + ") > 0"
                " AND OCTET_LENGTH(" + value + ") > 0"
                " AND BINARY " + label + " NOT IN (" + previousLabels + ")"
                " THEN CONCAT(" + label + ", ' ', " + value + ") END";
            SQLPARAMS_PUSH(params, "s", std::string, handlerLabel);
            previousLabels += ", COALESCE(IF(OCTET_LENGTH(" + value +
                ") > 0, BINARY " + label + ", NULL), '')";
        }

        const auto waybillLabel = ZH_WORDS_GETTER("flow-approval.summary-label.waybill-no");
        condition += ", CASE WHEN fi.flow_type = 1 AND OCTET_LENGTH(fi.business_code) > 0"
            " AND BINARY ? NOT IN (" + previousLabels + ")"
            " THEN CONCAT(?, ' ', fi.business_code COLLATE utf8mb4_0900_ai_ci) END,"
            " CASE WHEN OCTET_LENGTH(fi.current_handler_names) > 0"
            " THEN CONCAT(?, ' ', fi.current_handler_names) END)) > 0";
        SQLPARAMS_PUSH(params, "s", std::string, waybillLabel);
        SQLPARAMS_PUSH(params, "s", std::string, handlerLabel);
        SQLPARAMS_PUSH(params, "s", std::string, waybillLabel);
        SQLPARAMS_PUSH(params, "s", std::string, handlerLabel);
    }

    return condition;
}

uint64_t FlowInstanceDAO::countPending(const PendingApprovalQuery::Wrapper& query,
    int64_t enterpriseId, const std::string& employeeId)
{
    SqlParams params;
    std::string statement = "SELECT COUNT(*)";
    statement += PENDING_FROM;
    statement += buildPendingCondition(query, enterpriseId, employeeId, params);

    auto prepared = prepareQuery(*sqlSession, statement, params);
    std::unique_ptr<ResultSet> resultSet(prepared->executeQuery());
    if (!resultSet->next())
    {
        throw std::runtime_error("Pending approval count returned no result");
    }
    return resultSet->getUInt64(1);
}

std::list<PendingApprovalRow> FlowInstanceDAO::selectPendingWithPage(
    const PendingApprovalQuery::Wrapper& query,
    int64_t enterpriseId, const std::string& employeeId)
{
    SqlParams params;
    std::string statement =
        "SELECT fi.instance_id, fi.flow_type, fi.audit_status, fi.current_task_id,"
        " fi.current_task_name, fi.current_handler_names, fi.business_code, fi.create_time,"
        " fi.extend_field1, fi.extend_field_name1, fi.extend_field2, fi.extend_field_name2,"
        " fi.extend_field3, fi.extend_field_name3, fi.extend_field4, fi.extend_field_name4,"
        " fi.extend_field5, fi.extend_field_name5, fi.extend_field6, fi.extend_field_name6,"
        " fi.extend_field7, fi.extend_field_name7, fi.extend_field8, fi.extend_field_name8,"
        " fi.extend_field9, fi.extend_field_name9, fi.extend_field10, fi.extend_field_name10,"
        " COALESCE(e.actual_name, '') AS initiator_name";
    statement += PENDING_FROM;
    statement += buildPendingCondition(query, enterpriseId, employeeId, params);
    statement += " ORDER BY fi.create_time DESC, fi.instance_id DESC LIMIT ? OFFSET ?";

    const uint64_t pageIndex = query->pageIndex.getValue(1);
    const uint64_t pageSize = query->pageSize.getValue(10);
    const uint64_t offset = (pageIndex - 1) * pageSize;
    SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);
    SQLPARAMS_PUSH(params, "ull", uint64_t, offset);

    auto prepared = prepareQuery(*sqlSession, statement, params);
    std::unique_ptr<ResultSet> resultSet(prepared->executeQuery());
    PendingApprovalMapper mapper;
    std::list<PendingApprovalRow> rows;
    while (resultSet->next())
    {
        rows.push_back(mapper.mapper(resultSet.get()));
    }
    return rows;
}

PtrFlowInstanceDO FlowInstanceDAO::lockInstance(uint64_t instanceId, int64_t enterpriseId)
{
    const std::string statement =
        "SELECT instance_id, flow_id, flow_type, audit_status, initiator_id,"
        " current_task_id, current_handlers, finish_time, business_id FROM t_flow_instance"
        " WHERE instance_id = ? AND enterprise_id = ? FOR UPDATE";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, instanceId);
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
    auto prepared = prepareQuery(*sqlSession, statement, params);
    std::unique_ptr<ResultSet> result(prepared->executeQuery());
    if (!result->next())
    {
        return nullptr;
    }

    auto instance = std::make_shared<FlowInstanceDO>();
    instance->setInstanceId(result->getUInt64("instance_id"));
    instance->setFlowId(result->getUInt64("flow_id"));
    instance->setFlowType(result->getInt("flow_type"));
    instance->setAuditStatus(result->getInt("audit_status"));
    instance->setInitiatorId(result->getUInt64("initiator_id"));
    instance->setCurrentTaskId(result->getUInt64("current_task_id"));
    instance->setCurrentHandlers(result->getString("current_handlers"));
    if (!result->isNull("business_id"))
    {
        instance->setBusinessId(result->getUInt64("business_id"));
    }
    if (!result->isNull("finish_time"))
    {
        instance->setFinishTime(result->getString("finish_time"));
    }
    return instance;
}

std::vector<std::shared_ptr<FlowInstanceTaskDO>> FlowInstanceDAO::lockTasks(
    uint64_t instanceId, int64_t enterpriseId, uint64_t flowId)
{
    const std::string statement =
        "SELECT instance_task_id, task_id, task_type, task_name, handlers,"
        " handler_names, operate_code, handle_flag FROM t_flow_instance_task"
        " WHERE instance_id = ? AND enterprise_id = ? AND flow_id = ?"
        " ORDER BY instance_task_id ASC FOR UPDATE";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, instanceId);
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
    SQLPARAMS_PUSH(params, "ull", uint64_t, flowId);
    auto prepared = prepareQuery(*sqlSession, statement, params);
    std::unique_ptr<ResultSet> result(prepared->executeQuery());
    std::vector<std::shared_ptr<FlowInstanceTaskDO>> tasks;
    while (result->next())
    {
        auto task = std::make_shared<FlowInstanceTaskDO>();
        task->setInstanceTaskId(result->getUInt64("instance_task_id"));
        task->setTaskId(result->getUInt64("task_id"));
        task->setTaskType(result->getInt("task_type"));
        task->setTaskName(result->getString("task_name"));
        task->setHandlers(result->getString("handlers"));
        task->setHandlerNames(result->getString("handler_names"));
        task->setOperateCode(result->getString("operate_code"));
        task->setHandleFlag(result->getInt("handle_flag"));
        tasks.push_back(std::move(task));
    }
    return tasks;
}

void FlowInstanceDAO::finishTask(
    uint64_t instanceTaskId, int32_t status, const std::string& remark)
{
    const std::string statement =
        "UPDATE t_flow_instance_task SET handle_flag = 1, audit_status = ?,"
        " audit_remark = NULLIF(CONVERT(CAST(? AS BINARY) USING utf8mb4), ''),"
        " finish_time = CURRENT_TIMESTAMP"
        " WHERE instance_task_id = ? AND handle_flag = 0";
    SqlParams params;
    SQLPARAMS_PUSH(params, "i", int32_t, status);
    SQLPARAMS_PUSH(params, "s", std::string, remark);
    SQLPARAMS_PUSH(params, "ull", uint64_t, instanceTaskId);
    writeOne(*sqlSession, statement, params);
}

void FlowInstanceDAO::insertAuditRecord(const FlowInstanceTaskRecordDO& record)
{
    const std::string statement =
        "INSERT INTO t_flow_instance_task_record"
        " (record_id, instance_id, flow_id, enterprise_id, task_id, handler, audit_status, audit_remark)"
        " VALUES (UUID_SHORT(), ?, ?, ?, ?, ?, ?,"
        " NULLIF(CONVERT(CAST(? AS BINARY) USING utf8mb4), ''))";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, record.getInstanceId());
    SQLPARAMS_PUSH(params, "ull", uint64_t, record.getFlowId());
    SQLPARAMS_PUSH(params, "ull", uint64_t, record.getEnterpriseId());
    SQLPARAMS_PUSH(params, "ull", uint64_t, record.getTaskId());
    SQLPARAMS_PUSH(params, "ull", uint64_t, record.getHandler());
    SQLPARAMS_PUSH(params, "i", int32_t, record.getAuditStatus());
    SQLPARAMS_PUSH(params, "s", std::string, record.getAuditRemark());
    writeOne(*sqlSession, statement, params);
}

void FlowInstanceDAO::moveToTask(uint64_t instanceId, const FlowInstanceTaskDO& task)
{
    const std::string statement =
        "UPDATE t_flow_instance SET current_task_id = ?, current_task_name = ?,"
        " current_handlers = ?, current_handler_names = ?, current_operate_code = ?"
        " WHERE instance_id = ? AND audit_status = 2 AND finish_time IS NULL";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, task.getTaskId());
    SQLPARAMS_PUSH(params, "s", std::string, task.getTaskName());
    SQLPARAMS_PUSH(params, "s", std::string, task.getHandlers());
    SQLPARAMS_PUSH(params, "s", std::string, task.getHandlerNames());
    SQLPARAMS_PUSH(params, "s", std::string, task.getOperateCode());
    SQLPARAMS_PUSH(params, "ull", uint64_t, instanceId);
    writeOne(*sqlSession, statement, params);
}

void FlowInstanceDAO::finishInstance(uint64_t instanceId, int32_t status)
{
    const std::string statement =
        "UPDATE t_flow_instance SET audit_status = ?, finish_time = CURRENT_TIMESTAMP"
        " WHERE instance_id = ? AND audit_status = 2 AND finish_time IS NULL";
    SqlParams params;
    SQLPARAMS_PUSH(params, "i", int32_t, status);
    SQLPARAMS_PUSH(params, "ull", uint64_t, instanceId);
    writeOne(*sqlSession, statement, params);
}

void FlowInstanceDAO::addRejectedWaitHandle(uint64_t initiatorId, int32_t flowType)
{
    const std::string statement =
        "INSERT INTO t_flow_wait_handle (id, employee_id, flow_type, num)"
        " VALUES (UUID_SHORT(), ?, ?, 1)"
        " AS incoming ON DUPLICATE KEY UPDATE num ="
        " IF(t_flow_wait_handle.employee_id = incoming.employee_id"
        " AND t_flow_wait_handle.flow_type = incoming.flow_type, t_flow_wait_handle.num + 1,"
        " t_flow_wait_handle.num)";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, initiatorId);
    SQLPARAMS_PUSH(params, "i", int32_t, flowType);
    if (prepareQuery(*sqlSession, statement, params)->executeUpdate() == 0)
    {
        throw std::runtime_error("Could not update the initiator wait count");
    }
}

bool FlowInstanceDAO::finalizeLinkedBusiness(int32_t flowType, uint64_t businessId,
    uint64_t instanceId, int64_t enterpriseId, int32_t status)
{
    const char* statement;
    switch (flowType)
    {
    case WAYBILL_APPROVAL:
        statement = "UPDATE t_waybill SET audit_status = ?"
            " WHERE waybill_id = ? AND flow_instance_id = ? AND enterprise_id = ?"
            " AND audit_status IN (1, 2) AND waybill_status <> 50";
        break;
    case OIL_CARD_RECHARGE_APPROVAL:
        statement = "UPDATE t_waybill_oil_card_recharge_apply SET audit_status = ?"
            " WHERE recharge_apply_id = ? AND flow_instance_id = ? AND enterprise_id = ?"
            " AND audit_status IN (1, 2) AND recharge_flag = 0 AND disabled_flag = 0";
        break;
    case PAY_ORDER_APPROVAL:
        statement = "UPDATE t_pay_order SET audit_status = ?"
            " WHERE pay_order_id = ? AND flow_instance_id = ? AND enterprise_id = ?"
            " AND audit_status IN (1, 2) AND verification_flag = 0";
        break;
    case RECEIVE_ORDER_APPROVAL:
    {
        // Receipt approval status belongs to the flow instance.
        SqlParams params;
        SQLPARAMS_PUSH(params, "ull", uint64_t, businessId);
        SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
        auto query = prepareQuery(*sqlSession,
            "SELECT receive_order_id FROM t_receive_order"
            " WHERE receive_order_id = ? AND enterprise_id = ? AND deleted_flag = 0 FOR UPDATE",
            params);
        std::unique_ptr<ResultSet> result(query->executeQuery());
        return result->next();
    }
    default:
        return false;
    }

    SqlParams params;
    SQLPARAMS_PUSH(params, "i", int32_t, status);
    SQLPARAMS_PUSH(params, "ull", uint64_t, businessId);
    SQLPARAMS_PUSH(params, "ull", uint64_t, instanceId);
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
    return prepareQuery(*sqlSession, statement, params)->executeUpdate() == 1;
}
