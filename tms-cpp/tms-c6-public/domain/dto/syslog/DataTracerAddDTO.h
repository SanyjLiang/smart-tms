#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/11 18:10:00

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
#ifndef _DATATRACERADDDTO_H_
#define _DATATRACERADDDTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of the syslog service (maintained by group j2).
 * Endpoint: POST /syslog/data/tracer/log/add (DataTracer, add one document operation log).
 * One record describes one operation on a business document, for example a waybill.
 * The field names must stay identical to the JSON body the syslog service expects.
 */
class DataTracerAddDTO : public oatpp::DTO
{
	DTO_INIT(DataTracerAddDTO, DTO)

	// Business document id, e.g. t_waybill.id
	DTO_FIELD(Int64, businessId);
	// Business document type, 6 = waybill (see syslog dictionary)
	DTO_FIELD(Int32, businessType);
	// Business document type name
	DTO_FIELD(String, businessTypeDesc);
	// Operation type: 1 save, 2 update, 3 delete, 4 approve
	DTO_FIELD(Int32, operateType);
	// Operation type name
	DTO_FIELD(String, operateTypeDesc);
	// Operation content in free text
	DTO_FIELD(String, operateContent);
	// Field diff of the operation, optional
	DTO_FIELD(String, diff);
	// Operator id
	DTO_FIELD(String, operatorId);
	// Operator name
	DTO_FIELD(String, operatorName);
	// Operator type: 1 employee, 2 driver, 3 shipper, 4 system
	DTO_FIELD(Int32, operatorType);
	// Operator type name
	DTO_FIELD(String, operatorTypeDesc);
	// Extra data as a JSON string, e.g. {"waybill_no":"WB20261014008"}
	DTO_FIELD(String, extraData);
	// Client ip
	DTO_FIELD(String, ip);
	// Client user agent
	DTO_FIELD(String, userAgent);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DATATRACERADDDTO_H_
