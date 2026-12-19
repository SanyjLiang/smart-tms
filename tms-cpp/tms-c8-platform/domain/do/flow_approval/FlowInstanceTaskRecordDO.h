#pragma once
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
#ifndef C8_PLATFORM_FLOW_INSTANCE_TASK_RECORD_DO_H_
#define C8_PLATFORM_FLOW_INSTANCE_TASK_RECORD_DO_H_

#include "../DoInclude.h"
#include <cstdint>

class FlowInstanceTaskRecordDO : public BaseDO
{
    MYSQL_SYNTHESIZE(uint64_t, recordId, RecordId);
    MYSQL_SYNTHESIZE(uint64_t, instanceId, InstanceId);
    MYSQL_SYNTHESIZE(uint64_t, flowId, FlowId);
    MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(uint64_t, taskId, TaskId);
    MYSQL_SYNTHESIZE(uint64_t, handler, Handler);
    MYSQL_SYNTHESIZE(int32_t, auditStatus, AuditStatus);
    MYSQL_SYNTHESIZE(std::string, auditRemark, AuditRemark);

public:
    FlowInstanceTaskRecordDO() : BaseDO("t_flow_instance_task_record")
    {
        MYSQL_ADD_FIELD_PK("record_id", "ull", recordId);
        MYSQL_ADD_FIELD("instance_id", "ull", instanceId);
        MYSQL_ADD_FIELD("flow_id", "ull", flowId);
        MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
        MYSQL_ADD_FIELD("task_id", "ull", taskId);
        MYSQL_ADD_FIELD("handler", "ull", handler);
        MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
        MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
    }
};

#endif // C8_PLATFORM_FLOW_INSTANCE_TASK_RECORD_DO_H_
