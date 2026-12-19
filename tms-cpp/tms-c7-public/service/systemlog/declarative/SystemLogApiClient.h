#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/12/11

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
 * 系统日志服务（j2）声明式客户端。
 * 请求执行器组件名称为 "j2-log"，在 OtherComponent.hpp 中注册。
 */
class SystemLogApiClient : public oatpp::web::client::ApiClient
{
#include OATPP_CODEGEN_BEGIN(ApiClient)

	API_CLIENT_INIT(SystemLogApiClient);

	// 新增操作日志，远程路径：POST /syslog/operate-log/add
	API_CALL(API_M_POST, "syslog/operate-log/add", addOperateLog, API_HANDLER_AUTN_HEADER,
		BODY_DTO(Object<OperateLogAddDTO>, body));

	// 新增单据操作日志，远程路径：POST /syslog/data/tracer/log/add
	API_CALL(API_M_POST, "syslog/data/tracer/log/add", addDataTracerLog, API_HANDLER_AUTN_HEADER,
		BODY_DTO(Object<DataTracerAddDTO>, body));

#include OATPP_CODEGEN_END(ApiClient)
};

#endif // !_SYSTEM_LOG_API_CLIENT_H_
