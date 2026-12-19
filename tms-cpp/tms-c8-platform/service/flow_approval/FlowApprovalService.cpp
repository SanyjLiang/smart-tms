/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/24 19:05:50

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
#include "FlowApprovalService.h"
#include "dao/flow_approval/FlowInstanceDAO.h"
#include "Macros.h"

#include <algorithm>
#include <charconv>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace {
constexpr int32_t PROCESSING = 2;
constexpr int32_t APPROVED = 3;
constexpr int32_t REJECTED = 4;
constexpr int32_t COPIED = 5;
constexpr int32_t APPROVAL_TASK = 2;
constexpr int32_t COPY_TASK = 4;
constexpr int32_t WAYBILL_APPROVAL = 1;

class ApprovalTransaction
{
public:
    explicit ApprovalTransaction(SqlSession& session) : connection_(session.getConnection())
    {
        if (!connection_)
        {
            throw std::runtime_error("Database connection is unavailable");
        }
        connection_->setAutoCommit(false);
    }

    ~ApprovalTransaction()
    {
        try
        {
            if (!committed_)
            {
                connection_->rollback();
            }
            connection_->setAutoCommit(true);
        }
        catch (const std::exception& error)
        {
            std::cerr << "Approval transaction cleanup failed: " << error.what() << '\n';
        }
    }

    void commit()
    {
        connection_->commit();
        committed_ = true;
    }

private:
    sql::Connection* connection_;
    bool committed_ = false;
};

std::vector<uint64_t> parseHandlers(std::string_view handlers)
{
    std::vector<uint64_t> ids;
    while (!handlers.empty())
    {
        const auto comma = handlers.find(',');
        const auto token = handlers.substr(0, comma);
        uint64_t id = 0;
        const auto end = token.data() + token.size();
        const auto parsed = std::from_chars(token.data(), end, id);
        if (parsed.ec != std::errc{} || parsed.ptr != end || id == 0 ||
            (token.size() > 1 && token.front() == '0'))
        {
            throw std::runtime_error("Invalid task handler list");
        }

        if (std::find(ids.begin(), ids.end(), id) == ids.end())
        {
            ids.push_back(id);
        }
        if (comma == std::string_view::npos)
        {
            break;
        }
        handlers.remove_prefix(comma + 1);
    }
    return ids;
}

bool hasHandler(const std::string& handlers, uint64_t employeeId)
{
    const auto ids = parseHandlers(handlers);
    return std::find(ids.begin(), ids.end(), employeeId) != ids.end();
}

void recordDecision(FlowInstanceDAO& dao, FlowInstanceTaskRecordDO& record,
    const FlowInstanceTaskDO& task, uint64_t employeeId, int32_t status,
    const std::string& remark)
{
    record.setTaskId(task.getTaskId());
    record.setHandler(employeeId);
    record.setAuditStatus(status);
    record.setAuditRemark(remark);
    dao.insertAuditRecord(record);
}
}

PendingApprovalPageDTO::Wrapper FlowApprovalService::listPending(
    const PendingApprovalQuery::Wrapper& query,
    int64_t enterpriseId, const std::string& employeeId)
{
    auto page = PendingApprovalPageDTO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    page->rows = oatpp::List<PendingApprovalDTO::Wrapper>::createShared();

    FlowInstanceDAO dao;
    const auto total = dao.countPending(query, enterpriseId, employeeId);
    page->total = static_cast<int64_t>(total);
    page->calcPages();
    if (page->pageIndex.getValue(1) > static_cast<uint64_t>(page->pages.getValue(0)))
    {
        return page;
    }

    const auto handlerLabel = ZH_WORDS_GETTER("flow-approval.summary-label.current-handlers");
    const auto waybillLabel = ZH_WORDS_GETTER("flow-approval.summary-label.waybill-no");
    for (const auto& row : dao.selectPendingWithPage(query, enterpriseId, employeeId))
    {
        auto dto = PendingApprovalDTO::createShared();
        const auto& instance = row.instance;
        ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, instance,
            instanceId, InstanceId, flowType, FlowType, auditStatus, AuditStatus,
            currentTaskId, CurrentTaskId, currentTaskName, CurrentTaskName,
            currentHandlerNames, CurrentHandlerNames, createTime, CreateTime);
        dto->initiatorName = row.initiatorName;
        dto->summaryFields = oatpp::List<ApprovalSummaryFieldDTO::Wrapper>::createShared();
        const auto addSummaryField = [&](const std::string& label, const std::string& value) {
            if (label.empty() || value.empty() || label == handlerLabel ||
                std::any_of(dto->summaryFields->begin(), dto->summaryFields->end(),
                    [&](const auto& field) { return field->label.getValue("") == label; }))
            {
                return;
            }
            auto field = ApprovalSummaryFieldDTO::createShared();
            field->label = label;
            field->value = value;
            dto->summaryFields->push_back(field);
        };
        const std::pair<std::string, std::string> fields[] = {
            {instance->getExtendFieldName1(), instance->getExtendField1()},
            {instance->getExtendFieldName2(), instance->getExtendField2()},
            {instance->getExtendFieldName3(), instance->getExtendField3()},
            {instance->getExtendFieldName4(), instance->getExtendField4()},
            {instance->getExtendFieldName5(), instance->getExtendField5()},
            {instance->getExtendFieldName6(), instance->getExtendField6()},
            {instance->getExtendFieldName7(), instance->getExtendField7()},
            {instance->getExtendFieldName8(), instance->getExtendField8()},
            {instance->getExtendFieldName9(), instance->getExtendField9()},
            {instance->getExtendFieldName10(), instance->getExtendField10()}
        };
        for (const auto& [label, value] : fields)
        {
            addSummaryField(label, value);
        }
        if (instance->getFlowType() == WAYBILL_APPROVAL)
        {
            addSummaryField(waybillLabel, instance->getBusinessCode());
        }
        page->addData(dto);
    }
    return page;
}

ApprovalAuditOutcome FlowApprovalService::audit(
    uint64_t instanceId, int64_t enterpriseId, uint64_t employeeId,
    uint64_t expectedTaskId, int32_t decision, const std::string& remark)
{
    FlowInstanceDAO dao;
    ApprovalTransaction transaction(*dao.getSqlSession());
    const auto instance = dao.lockInstance(instanceId, enterpriseId);
    if (!instance)
    {
        return ApprovalAuditOutcome::notFound;
    }
    if (instance->getAuditStatus() != PROCESSING || instance->getFinishTimePtr())
    {
        return ApprovalAuditOutcome::conflict;
    }
    if (!hasHandler(instance->getCurrentHandlers(), employeeId))
    {
        return ApprovalAuditOutcome::forbidden;
    }

    const uint64_t currentTaskId = instance->getCurrentTaskId();
    if (expectedTaskId != currentTaskId)
    {
        return ApprovalAuditOutcome::conflict;
    }
    const uint64_t flowId = instance->getFlowId();
    const uint64_t initiatorId = instance->getInitiatorId();
    const auto tasks = dao.lockTasks(instanceId, enterpriseId, flowId);
    const auto finish = [&](int32_t status) {
        const auto businessIdValue = instance->getBusinessIdPtr();
        const auto businessId = businessIdValue ? *businessIdValue : 0;
        if (businessId == 0 || !dao.finalizeLinkedBusiness(instance->getFlowType(),
            businessId, instanceId, enterpriseId, status))
        {
            return ApprovalAuditOutcome::businessConflict;
        }
        dao.finishInstance(instanceId, status);
        if (status == REJECTED)
        {
            dao.addRejectedWaitHandle(initiatorId, instance->getFlowType());
        }
        transaction.commit();
        return ApprovalAuditOutcome::saved;
    };
    const auto current = std::find_if(tasks.begin(), tasks.end(), [&](const auto& task) {
        return task->getTaskId() == currentTaskId && task->getHandleFlag() == 0;
    });
    if (current == tasks.end() || (*current)->getTaskType() != APPROVAL_TASK)
    {
        return ApprovalAuditOutcome::conflict;
    }
    if (!hasHandler((*current)->getHandlers(), employeeId))
    {
        return ApprovalAuditOutcome::forbidden;
    }

    FlowInstanceTaskRecordDO record;
    record.setInstanceId(instanceId);
    record.setFlowId(flowId);
    record.setEnterpriseId(enterpriseId);
    dao.finishTask((*current)->getInstanceTaskId(), decision, remark);
    recordDecision(dao, record, **current, employeeId, decision, remark);

    if (decision == REJECTED)
    {
        return finish(REJECTED);
    }

    for (auto next = std::next(current); next != tasks.end(); ++next)
    {
        const auto& task = **next;
        if (task.getHandleFlag() != 0)
        {
            continue;
        }
        if (task.getTaskType() == COPY_TASK)
        {
            dao.finishTask(task.getInstanceTaskId(), COPIED, "");
            for (const auto handler : parseHandlers(task.getHandlers()))
            {
                recordDecision(dao, record, task, handler, COPIED, "");
            }
            continue;
        }
        if (task.getTaskType() != APPROVAL_TASK)
        {
            return ApprovalAuditOutcome::conflict;
        }
        if (task.getOperateCode().empty() && hasHandler(task.getHandlers(), initiatorId))
        {
            dao.finishTask(task.getInstanceTaskId(), APPROVED, "");
            recordDecision(dao, record, task, initiatorId, APPROVED, "");
            continue;
        }
        if (parseHandlers(task.getHandlers()).empty())
        {
            return ApprovalAuditOutcome::conflict;
        }

        dao.moveToTask(instanceId, task);
        transaction.commit();
        return ApprovalAuditOutcome::saved;
    }

    return finish(APPROVED);
}
