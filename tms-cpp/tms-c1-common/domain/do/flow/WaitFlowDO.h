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
    // 流程类型
    MYSQL_SYNTHESIZE(int, flowType, FlowType);
    // 审批状态：1待审核 2审核中 3通过 4驳回 5抄送 9撤销
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    // 发起人id
    MYSQL_SYNTHESIZE(string, initiatorId, InitiatorId);
    // 当前任务id
    MYSQL_SYNTHESIZE(string, currentTaskId, CurrentTaskId);
    // 当前节点名称，如"审批节点"
    MYSQL_SYNTHESIZE(string, currentTaskName, CurrentTaskName);
    // 当前任务处理人id，多人用逗号分隔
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
    // 申请备注
    MYSQL_SYNTHESIZE(string, remark, Remark);
    // 流程结束时间
    MYSQL_SYNTHESIZE(string, finishTime, FinishTime);
    // 创建时间
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    // 更新时间
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

    // ===== 以下为联表或JSON展开得到的展示字段，不确定是 t_flow_instance 的列，不注册 =====
    // 待审核任务主键id（t_flow_instance_task.instance_task_id，提交审核用）
    MYSQL_SYNTHESIZE(string, instanceTaskId, InstanceTaskId);
    // 审批类型名称（t_flow.flow_name）
    MYSQL_SYNTHESIZE(string, flowName, FlowName);
    // 提交人姓名（t_employee.actual_name）
    MYSQL_SYNTHESIZE(string, initiatorName, InitiatorName);
    // 运单号
    MYSQL_SYNTHESIZE(string, waybillNumber, WaybillNumber);
    // 货主简称
    MYSQL_SYNTHESIZE(string, shortName, ShortName);
    // 司机姓名
    MYSQL_SYNTHESIZE(string, driverName, DriverName);

    // 车牌号
    MYSQL_SYNTHESIZE(string, vehicleNumber, VehicleNumber);
    // 金额（付款/充值/收款）
    MYSQL_SYNTHESIZE(double, amount, Amount);
    // 油卡号
    MYSQL_SYNTHESIZE(string, oilCardNo, OilCardNo);
    // 客户简称
    MYSQL_SYNTHESIZE(string, customerShortName, CustomerShortName);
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
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD("finish_time", "s", finishTime);
        MYSQL_ADD_FIELD("create_time", "s", createTime);
        MYSQL_ADD_FIELD("update_time", "s", updateTime);
    }
};

typedef std::shared_ptr<WaitFlowDO> PtrWaitFlowDO;