/*
 Copyright Zero One Star. All rights reserved.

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
#ifndef _SYSTEM_LOG_DTO_H_
#define _SYSTEM_LOG_DTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of the remote endpoint "add operate log" (j2 /operate-log/add).
 */
class OperateLogAddDTO : public oatpp::DTO
{
	DTO_INIT(OperateLogAddDTO, DTO);

	// Operator id
	DTO_FIELD(Int64, operateUserId);
	// Operator name
	DTO_FIELD(String, operateUserName);
	// Enterprise id
	DTO_FIELD(Int64, enterpriseId);
	// Business module, for example "waybill"
	DTO_FIELD(String, module);
	// Operation content, for example "modify the lead seal number"
	DTO_FIELD(String, content);
	// Request path
	DTO_FIELD(String, url);
	// Request method
	DTO_FIELD(String, method);
	// Request parameters
	DTO_FIELD(String, param);
	// Request result, 0 failed, 1 succeeded
	DTO_FIELD(Int32, successFlag);
	// Failure reason, filled when the request failed
	DTO_FIELD(String, failReason);
	// Request ip address
	DTO_FIELD(String, ip);
	// Browser user agent
	DTO_FIELD(String, userAgent);
};

/**
 * Request body of the remote endpoint "add data tracer log" (j2 /data/tracer/log/add).
 */
class DataTracerAddDTO : public oatpp::DTO
{
	DTO_INIT(DataTracerAddDTO, DTO);

	// Business document id
	DTO_FIELD(Int64, businessId);
	// Business document type, 6 waybill, 7 order, 8 pay order, 10 oil card
	DTO_FIELD(Int32, businessType);
	// Business document type description
	DTO_FIELD(String, businessTypeDesc);
	// Operate type, 1 save, 2 update, 3 delete, 4 audit
	DTO_FIELD(Int32, operateType);
	// Operate type description
	DTO_FIELD(String, operateTypeDesc);
	// Operation content
	DTO_FIELD(String, operateContent);
	// Changed fields as a diff text
	DTO_FIELD(String, diff);
	// Operator id
	DTO_FIELD(Int64, operatorId);
	// Operator name
	DTO_FIELD(String, operatorName);
	// Operator type, 1 employee, 2 driver, 3 shipper, 4 system
	DTO_FIELD(Int32, operatorType);
	// Operator type description
	DTO_FIELD(String, operatorTypeDesc);
	// Extra information as a json text
	DTO_FIELD(String, extraData);
	// Operation ip address
	DTO_FIELD(String, ip);
	// Browser user agent
	DTO_FIELD(String, userAgent);
};

/**
 * Response body of the remote endpoint which returns a long value.
 */
class SystemLogJsonVOLongDTO : public oatpp::DTO
{
	DTO_INIT(SystemLogJsonVOLongDTO, DTO);

	DTO_FIELD(Int32, code);
	DTO_FIELD(String, message);
	DTO_FIELD(Int64, data);
};

/**
 * Response body of the remote endpoint which returns a string value.
 */
class SystemLogJsonVOStringDTO : public oatpp::DTO
{
	DTO_INIT(SystemLogJsonVOStringDTO, DTO);

	DTO_FIELD(Int32, code);
	DTO_FIELD(String, message);
	DTO_FIELD(String, data);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_SYSTEM_LOG_DTO_H_
