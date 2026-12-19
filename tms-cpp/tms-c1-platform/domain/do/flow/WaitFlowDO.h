#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zero-one
 @Date: 2025/11/25 14:00:00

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
#include "../DoInclude.h"

class WaitFlowDO : public BaseDO {
    // 审批实例id
    MYSQL_SYNTHESIZE(string, instanceId, InstanceId);
    // 流程id
    MYSQL_SYNTHESIZE(string, flowId, FlowId);
    // 企业id
    MYSQL_SYNTHESIZE(string, enterpriseId, EnterpriseId);
    // 流程类型：1运单调度 2油卡充值 3付款 4收款
    MYSQL_SYNTHESIZE(int, flowType, FlowType);
    // 审批状态：1待审核 2审核中 3通过 4驳回 5抄送 9撤销
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    // 发起人id
    MYSQL_SYNTHESIZE(string, initiatorId, InitiatorId);
    // 当前任务id（流程定义节点id，不是实例任务id）
    MYSQL_SYNTHESIZE(string, currentTaskId, CurrentTaskId);
    // 当前节点名称，如"审批节点"
    MYSQL_SYNTHESIZE(string, currentTaskName, CurrentTaskName);
    // 当前任务处理人id，多人逗号分隔
    MYSQL_SYNTHESIZE(string, currentHandlers, CurrentHandlers);
    // 当前任务处理人名称
    MYSQL_SYNTHESIZE(string, currentHandlerNames, CurrentHandlerNames);
    // 当前任务的操作代码
    MYSQL_SYNTHESIZE(string, currentOperateCode, CurrentOperateCode);
    // 业务id
    MYSQL_SYNTHESIZE(string, businessId, BusinessId);
    // 业务编号
    MYSQL_SYNTHESIZE(string, businessCode, BusinessCode);
    // 业务数据快照（json）
    MYSQL_SYNTHESIZE(string, businessData, BusinessData);
    // 扩展字段1的值：运单号 / 油卡号 / 付款金额
    MYSQL_SYNTHESIZE(string, extendField1, ExtendField1);
    // 扩展字段1的名称，如"运单号"
    MYSQL_SYNTHESIZE(string, extendFieldName1, ExtendFieldName1);
    // 扩展字段2的值：货主简称 / 运单号 / 司机
    MYSQL_SYNTHESIZE(string, extendField2, ExtendField2);
    // 扩展字段2的名称
    MYSQL_SYNTHESIZE(string, extendFieldName2, ExtendFieldName2);
    // 扩展字段3的值：充值金额 / 车辆
    MYSQL_SYNTHESIZE(string, extendField3, ExtendField3);
    // 扩展字段3的名称
    MYSQL_SYNTHESIZE(string, extendFieldName3, ExtendFieldName3);
    // 扩展字段4的值：司机
    MYSQL_SYNTHESIZE(string, extendField4, ExtendField4);
    // 扩展字段4的名称
    MYSQL_SYNTHESIZE(string, extendFieldName4, ExtendFieldName4);
    // 扩展字段5的值：车辆
    MYSQL_SYNTHESIZE(string, extendField5, ExtendField5);
    // 扩展字段5的名称
    MYSQL_SYNTHESIZE(string, extendFieldName5, ExtendFieldName5);
    // 申请备注
    MYSQL_SYNTHESIZE(string, remark, Remark);
    // 流程结束时间
    MYSQL_SYNTHESIZE(string, finishTime, FinishTime);
    // 更新时间
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
    // 创建时间
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);

    // ===== 以下为联表得到，不是 t_flow_instance 的列，不注册 =====
    // 审批类型名称（t_flow.flow_name）
    MYSQL_SYNTHESIZE(string, flowName, FlowName);
    // 提交人姓名（t_employee.actual_name）
    MYSQL_SYNTHESIZE(string, initiatorName, InitiatorName);
public:
    WaitFlowDO() : BaseDO("t_flow_instance") {
        MYSQL_ADD_FIELD_PK("instance_id", "s", instanceId);
        MYSQL_ADD_FIELD("flow_id", "s", flowId);
        MYSQL_ADD_FIELD("enterprise_id", "s", enterpriseId);
        MYSQL_ADD_FIELD("flow_type", "i", flowType);
        MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
        MYSQL_ADD_FIELD("initiator_id", "s", initiatorId);
        MYSQL_ADD_FIELD("current_task_id", "s", currentTaskId);
        MYSQL_ADD_FIELD("current_task_name", "s", currentTaskName);
        MYSQL_ADD_FIELD("current_handlers", "s", currentHandlers);
        MYSQL_ADD_FIELD("current_handler_names", "s", currentHandlerNames);
        MYSQL_ADD_FIELD("current_operate_code", "s", currentOperateCode);
        MYSQL_ADD_FIELD("business_id", "s", businessId);
        MYSQL_ADD_FIELD("business_code", "s", businessCode);
        MYSQL_ADD_FIELD("business_data", "s", businessData);
        MYSQL_ADD_FIELD("extend_field1", "s", extendField1);
        MYSQL_ADD_FIELD("extend_field_name1", "s", extendFieldName1);
        MYSQL_ADD_FIELD("extend_field2", "s", extendField2);
        MYSQL_ADD_FIELD("extend_field_name2", "s", extendFieldName2);
        MYSQL_ADD_FIELD("extend_field3", "s", extendField3);
        MYSQL_ADD_FIELD("extend_field_name3", "s", extendFieldName3);
        MYSQL_ADD_FIELD("extend_field4", "s", extendField4);
        MYSQL_ADD_FIELD("extend_field_name4", "s", extendFieldName4);
        MYSQL_ADD_FIELD("extend_field5", "s", extendField5);
        MYSQL_ADD_FIELD("extend_field_name5", "s", extendFieldName5);
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD("finish_time", "s", finishTime);
        MYSQL_ADD_FIELD("update_time", "s", updateTime);
        MYSQL_ADD_FIELD("create_time", "s", createTime);
    }
};

typedef std::shared_ptr<WaitFlowDO> PtrWaitFlowDO;