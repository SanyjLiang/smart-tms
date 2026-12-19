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
#ifndef _SYSTEM_LOG_API_CLIENT_H_
#define _SYSTEM_LOG_API_CLIENT_H_

#include "oatpp/web/client/ApiClient.hpp"
#include "ApiHelper.h"
#include "domain/dto/systemlog/SystemLogDTO.h"

/**
 * Declarative client of the system log service (j2).
 * The executor component name is "j2-log", it is registered in OtherComponent.hpp.
 */
class SystemLogApiClient : public oatpp::web::client::ApiClient
{
#include OATPP_CODEGEN_BEGIN(ApiClient)

	API_CLIENT_INIT(SystemLogApiClient);

	// Add an operate log, remote path: POST /operate-log/add
	API_CALL(API_M_POST, "syslog/operate-log/add", addOperateLog, API_HANDLER_AUTN_HEADER,
		BODY_DTO(Object<OperateLogAddDTO>, body));

	// Add a bill (data tracer) log, remote path: POST /data/tracer/log/add
	API_CALL(API_M_POST, "syslog/data/tracer/log/add", addDataTracerLog, API_HANDLER_AUTN_HEADER,
		BODY_DTO(Object<DataTracerAddDTO>, body));


#include OATPP_CODEGEN_END(ApiClient)
};

#endif // !_SYSTEM_LOG_API_CLIENT_H_
