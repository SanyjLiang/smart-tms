#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Lunan
 @Date: 2026/11/24 13:30:00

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
#ifndef _FLOW_INSTANCE_DO_
#define _FLOW_INSTANCE_DO_

#include "DoInclude.h"

/**
 * Workflow instance data object, maps table t_flow_instance.
 */
class FlowInstanceDO : public BaseDO
{
	// Instance id
	MYSQL_SYNTHESIZE(uint64_t, instanceId, InstanceId);
	// Flow id
	MYSQL_SYNTHESIZE(uint64_t, flowId, FlowId);
	// Enterprise id
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// Flow type
	MYSQL_SYNTHESIZE(int, flowType, FlowType);
	// Audit status
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// Initiator id
	MYSQL_SYNTHESIZE(uint64_t, initiatorId, InitiatorId);
	// Current task id
	MYSQL_SYNTHESIZE(uint64_t, currentTaskId, CurrentTaskId);
	// Current task name
	MYSQL_SYNTHESIZE(string, currentTaskName, CurrentTaskName);
	// Current task handler ids
	MYSQL_SYNTHESIZE(string, currentHandlers, CurrentHandlers);
	// Current task handler names
	MYSQL_SYNTHESIZE(string, currentHandlerNames, CurrentHandlerNames);
	// Current task operate code
	MYSQL_SYNTHESIZE(string, currentOperateCode, CurrentOperateCode);
	// Business id,nullable
	MYSQL_SYNTHESIZE(uint64_t, businessId, BusinessId);
	// Business code,nullable
	MYSQL_SYNTHESIZE(string, businessCode, BusinessCode);
	// Business data
	MYSQL_SYNTHESIZE(string, businessData, BusinessData);
	// Extended business field 1,nullable
	MYSQL_SYNTHESIZE(string, extendField1, ExtendField1);
	// Extended business field name 1,nullable
	MYSQL_SYNTHESIZE(string, extendFieldName1, ExtendFieldName1);
	// Extended business field 2,nullable
	MYSQL_SYNTHESIZE(string, extendField2, ExtendField2);
	// Extended business field name 2, nullable
	MYSQL_SYNTHESIZE(string, extendFieldName2, ExtendFieldName2);
	// Extended business field 3, nullable
	MYSQL_SYNTHESIZE(string, extendField3, ExtendField3);
	// Extended business field name 3, nullable
	MYSQL_SYNTHESIZE(string, extendFieldName3, ExtendFieldName3);
	// Extended business field 4, nullable
	MYSQL_SYNTHESIZE(string, extendField4, ExtendField4);
	// Extended business field name 4, nullable
	MYSQL_SYNTHESIZE(string, extendFieldName4, ExtendFieldName4);
	// Extended business field 5, nullable
	MYSQL_SYNTHESIZE(string, extendField5, ExtendField5);
	// Extended business field name 5, nullable
	MYSQL_SYNTHESIZE(string, extendFieldName5, ExtendFieldName5);
	// Extended business field 6, nullable
	MYSQL_SYNTHESIZE(string, extendField6, ExtendField6);
	// Extended business field name 6,  nullable
	MYSQL_SYNTHESIZE(string, extendFieldName6, ExtendFieldName6);
	// Extended business field 7,  nullable
	MYSQL_SYNTHESIZE(string, extendField7, ExtendField7);
	// Extended business field name 7,  nullable
	MYSQL_SYNTHESIZE(string, extendFieldName7, ExtendFieldName7);
	// Extended business field 8,  nullable
	MYSQL_SYNTHESIZE(string, extendField8, ExtendField8);
	// Extended business field name 8,  nullable
	MYSQL_SYNTHESIZE(string, extendFieldName8, ExtendFieldName8);
	// Extended business field 9,  nullable
	MYSQL_SYNTHESIZE(string, extendField9, ExtendField9);
	// Extended business field name 9,  nullable
	MYSQL_SYNTHESIZE(string, extendFieldName9, ExtendFieldName9);
	// Extended business field 10,  nullable
	MYSQL_SYNTHESIZE(string, extendField10, ExtendField10);
	// Extended business field name 10,  nullable
	MYSQL_SYNTHESIZE(string, extendFieldName10, ExtendFieldName10);
	// Apply remark, nullable
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Workflow finish time, nullable
	MYSQL_SYNTHESIZE(string, finishTime, FinishTime);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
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
		MYSQL_ADD_FIELD_NULLABLE("finish_time", "dt", finishTime, true);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<FlowInstanceDO> PtrFlowInstanceDO;

#endif // !_FLOW_INSTANCE_DO_