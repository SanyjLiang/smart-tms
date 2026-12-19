#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/13 10:20:00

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
#ifndef _SYSLOGRESULTDTO_H_
#define _SYSLOGRESULTDTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response body of the syslog service.
 *
 * The service always answers with http 200, so the http status says nothing
 * about the result. The real outcome is carried here:
 * 10000 = success, 9995 = bad parameters, 9994 = server error.
 */
class SyslogResultDTO : public oatpp::DTO
{
	DTO_INIT(SyslogResultDTO, DTO)

	// Business result code, 10000 means success
	DTO_FIELD(Int32, code);
	// Business result message
	DTO_FIELD(String, message);
	// Result payload, "ok" on success, error detail on failure
	DTO_FIELD(String, data);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_SYSLOGRESULTDTO_H_
