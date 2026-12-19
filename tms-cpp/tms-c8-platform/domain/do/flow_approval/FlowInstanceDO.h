#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/24 17:00:00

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
#ifndef C8_PLATFORM_FLOW_INSTANCE_DO_H_
#define C8_PLATFORM_FLOW_INSTANCE_DO_H_

#include "../DoInclude.h"

class FlowInstanceDO : public BaseDO
{
    MYSQL_SYNTHESIZE(uint64_t, instanceId, InstanceId);
    MYSQL_SYNTHESIZE(uint64_t, flowId, FlowId);
    MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(int, flowType, FlowType);
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    MYSQL_SYNTHESIZE(uint64_t, initiatorId, InitiatorId);
    MYSQL_SYNTHESIZE(uint64_t, currentTaskId, CurrentTaskId);
    MYSQL_SYNTHESIZE(std::string, currentTaskName, CurrentTaskName);
    MYSQL_SYNTHESIZE(std::string, currentHandlers, CurrentHandlers);
    MYSQL_SYNTHESIZE(std::string, currentHandlerNames, CurrentHandlerNames);
    MYSQL_SYNTHESIZE(std::string, currentOperateCode, CurrentOperateCode);
    MYSQL_SYNTHESIZE(uint64_t, businessId, BusinessId);
    MYSQL_SYNTHESIZE(std::string, businessCode, BusinessCode);
    MYSQL_SYNTHESIZE(std::string, businessData, BusinessData);

    MYSQL_SYNTHESIZE(std::string, extendField1, ExtendField1);
    MYSQL_SYNTHESIZE(std::string, extendFieldName1, ExtendFieldName1);
    MYSQL_SYNTHESIZE(std::string, extendField2, ExtendField2);
    MYSQL_SYNTHESIZE(std::string, extendFieldName2, ExtendFieldName2);
    MYSQL_SYNTHESIZE(std::string, extendField3, ExtendField3);
    MYSQL_SYNTHESIZE(std::string, extendFieldName3, ExtendFieldName3);
    MYSQL_SYNTHESIZE(std::string, extendField4, ExtendField4);
    MYSQL_SYNTHESIZE(std::string, extendFieldName4, ExtendFieldName4);
    MYSQL_SYNTHESIZE(std::string, extendField5, ExtendField5);
    MYSQL_SYNTHESIZE(std::string, extendFieldName5, ExtendFieldName5);
    MYSQL_SYNTHESIZE(std::string, extendField6, ExtendField6);
    MYSQL_SYNTHESIZE(std::string, extendFieldName6, ExtendFieldName6);
    MYSQL_SYNTHESIZE(std::string, extendField7, ExtendField7);
    MYSQL_SYNTHESIZE(std::string, extendFieldName7, ExtendFieldName7);
    MYSQL_SYNTHESIZE(std::string, extendField8, ExtendField8);
    MYSQL_SYNTHESIZE(std::string, extendFieldName8, ExtendFieldName8);
    MYSQL_SYNTHESIZE(std::string, extendField9, ExtendField9);
    MYSQL_SYNTHESIZE(std::string, extendFieldName9, ExtendFieldName9);
    MYSQL_SYNTHESIZE(std::string, extendField10, ExtendField10);
    MYSQL_SYNTHESIZE(std::string, extendFieldName10, ExtendFieldName10);

    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::string, finishTime, FinishTime);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    FlowInstanceDO() : BaseDO("t_flow_instance")
    {
        MYSQL_ADD_FIELD_PK("instance_id", "ull", instanceId);
        MYSQL_ADD_FIELD("flow_id", "ull", flowId);
        MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
        MYSQL_ADD_FIELD("flow_type", "i", flowType);
        MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
        MYSQL_ADD_FIELD("initiator_id", "ull", initiatorId);
        MYSQL_ADD_FIELD("current_task_id", "ull", currentTaskId);
        MYSQL_ADD_FIELD("current_task_name", "s", currentTaskName);
        MYSQL_ADD_FIELD("current_handlers", "s", currentHandlers);
        MYSQL_ADD_FIELD("current_handler_names", "s", currentHandlerNames);
        MYSQL_ADD_FIELD("current_operate_code", "s", currentOperateCode);
        MYSQL_ADD_FIELD_NULLABLE("business_id", "ull", businessId, true);
        MYSQL_ADD_FIELD_NULLABLE("business_code", "s", businessCode, true);
        MYSQL_ADD_FIELD("business_data", "s", businessData);

        MYSQL_ADD_FIELD_NULLABLE("extend_field1", "s", extendField1, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field_name1", "s", extendFieldName1, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field2", "s", extendField2, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field_name2", "s", extendFieldName2, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field3", "s", extendField3, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field_name3", "s", extendFieldName3, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field4", "s", extendField4, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field_name4", "s", extendFieldName4, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field5", "s", extendField5, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field_name5", "s", extendFieldName5, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field6", "s", extendField6, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field_name6", "s", extendFieldName6, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field7", "s", extendField7, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field_name7", "s", extendFieldName7, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field8", "s", extendField8, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field_name8", "s", extendFieldName8, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field9", "s", extendField9, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field_name9", "s", extendFieldName9, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field10", "s", extendField10, true);
        MYSQL_ADD_FIELD_NULLABLE("extend_field_name10", "s", extendFieldName10, true);

        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("finish_time", "s", finishTime, true);
        MYSQL_ADD_FIELD("update_time", "s", updateTime);
        MYSQL_ADD_FIELD("create_time", "s", createTime);
    }
};

typedef std::shared_ptr<FlowInstanceDO> PtrFlowInstanceDO;

#endif // C8_PLATFORM_FLOW_INSTANCE_DO_H_