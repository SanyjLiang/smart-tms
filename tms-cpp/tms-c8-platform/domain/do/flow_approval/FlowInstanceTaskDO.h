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
#ifndef C8_PLATFORM_FLOW_INSTANCE_TASK_DO_H_
#define C8_PLATFORM_FLOW_INSTANCE_TASK_DO_H_

#include "../DoInclude.h"
#include <cstdint>

class FlowInstanceTaskDO : public BaseDO
{
    MYSQL_SYNTHESIZE(uint64_t, instanceTaskId, InstanceTaskId);
    MYSQL_SYNTHESIZE(uint64_t, taskId, TaskId);
    MYSQL_SYNTHESIZE(int32_t, taskType, TaskType);
    MYSQL_SYNTHESIZE(std::string, taskName, TaskName);
    MYSQL_SYNTHESIZE(std::string, handlers, Handlers);
    MYSQL_SYNTHESIZE(std::string, handlerNames, HandlerNames);
    MYSQL_SYNTHESIZE(std::string, operateCode, OperateCode);
    MYSQL_SYNTHESIZE(int32_t, handleFlag, HandleFlag);

public:
    FlowInstanceTaskDO() : BaseDO("t_flow_instance_task")
    {
        MYSQL_ADD_FIELD_PK("instance_task_id", "ull", instanceTaskId);
        MYSQL_ADD_FIELD("task_id", "ull", taskId);
        MYSQL_ADD_FIELD("task_type", "i", taskType);
        MYSQL_ADD_FIELD("task_name", "s", taskName);
        MYSQL_ADD_FIELD("handlers", "s", handlers);
        MYSQL_ADD_FIELD("handler_names", "s", handlerNames);
        MYSQL_ADD_FIELD("operate_code", "s", operateCode);
        MYSQL_ADD_FIELD("handle_flag", "i", handleFlag);
    }
};

#endif // C8_PLATFORM_FLOW_INSTANCE_TASK_DO_H_
