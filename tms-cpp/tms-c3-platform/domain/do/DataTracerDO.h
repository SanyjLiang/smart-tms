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
#ifndef _DATA_TRACER_DO_
#define _DATA_TRACER_DO_

#include "DoInclude.h"

/**
 * Business document operation record data object, maps table t_data_tracer.
 */
class DataTracerDO : public BaseDO
{
	// DataTracer id
	MYSQL_SYNTHESIZE(uint64_t, dataTracerId, DataTracerId);
	// Business document id
	MYSQL_SYNTHESIZE(uint64_t, businessId, BusinessId);
	// Business document type
	MYSQL_SYNTHESIZE(int, businessType, BusinessType);
	// Business document type description, varchar(200)
	MYSQL_SYNTHESIZE(string, businessTypeDesc, BusinessTypeDesc);
	// Operation type
	MYSQL_SYNTHESIZE(int, operateType, OperateType);
	// Operation type description
	MYSQL_SYNTHESIZE(string, operateTypeDesc, OperateTypeDesc);
	// Operation content,nullable
	MYSQL_SYNTHESIZE(string, operateContent, OperateContent);
	// Difference between the values before and after the operation,nullable
	MYSQL_SYNTHESIZE(string, diff, Diff);
	// Operator id
	MYSQL_SYNTHESIZE(uint64_t, operatorId, OperatorId);
	// Operator name
	MYSQL_SYNTHESIZE(string, operatorName, OperatorName);
	// Operator type, int
	MYSQL_SYNTHESIZE(int, operatorType, OperatorType);
	// Operator type description
	MYSQL_SYNTHESIZE(string, operatorTypeDesc, OperatorTypeDesc);
	// Extra data,nullable
	MYSQL_SYNTHESIZE(string, extraData, ExtraData);
	// Client IP address,nullable
	MYSQL_SYNTHESIZE(string, ip, Ip);
	// Client user agent, nullable
	MYSQL_SYNTHESIZE(string, userAgent, UserAgent);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	DataTracerDO() : BaseDO("t_data_tracer")
	{
		MYSQL_ADD_FIELD_PK("data_tracer_id", "ull", dataTracerId);
		MYSQL_ADD_FIELD("business_id", "ull", businessId);
		MYSQL_ADD_FIELD("business_type", "i", businessType);
		MYSQL_ADD_FIELD("business_type_desc", "s", businessTypeDesc);
		MYSQL_ADD_FIELD("operate_type", "i", operateType);
		MYSQL_ADD_FIELD("operate_type_desc", "s", operateTypeDesc);
		MYSQL_ADD_FIELD_NULLABLE("operate_content", "s", operateContent, true);
		MYSQL_ADD_FIELD_NULLABLE("diff", "s", diff, true);
		MYSQL_ADD_FIELD("operator_id", "ull", operatorId);
		MYSQL_ADD_FIELD("operator_name", "s", operatorName);
		MYSQL_ADD_FIELD("operator_type", "i", operatorType);
		MYSQL_ADD_FIELD("operator_type_desc", "s", operatorTypeDesc);
		MYSQL_ADD_FIELD_NULLABLE("extra_data", "s", extraData, true);
		MYSQL_ADD_FIELD_NULLABLE("ip", "s", ip, true);
		MYSQL_ADD_FIELD_NULLABLE("user_agent", "s", userAgent, true);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<DataTracerDO> PtrDataTracerDO;

#endif // !_DATA_TRACER_DO_