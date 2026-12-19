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
#ifndef _SYSTEM_LOG_SERVICE_H_
#define _SYSTEM_LOG_SERVICE_H_

#include <cstdint>
#include <string>
#include "domain/dto/PayloadDTO.h"

/**
 * Report business operations to the system log service (j2).
 * A failure of the remote call is logged and never breaks the caller,
 * because the log is not part of the business result.
 */
class SystemLogService
{
public:
	/**
	 * Add an operate log (t_operate_log of the remote service).
	 * @param payload: login identity, the operator id, name and enterprise id are taken from it
	 * @param module: business module name, for example "waybill"
	 * @param content: operation content, for example "modify lead seal number"
	 * @param url: request path of the current endpoint
	 * @param method: request method of the current endpoint
	 * @param param: request parameters as a text
	 * @param success: true when the business operation succeeded
	 * @param failReason: failure reason, used when success is false
	 * @param ip: request ip address, empty when it is unknown
	 * @param userAgent: browser user agent, empty when it is unknown
	 */
	void addOperateLog(const PayloadDTO& payload, const std::string& module,
		const std::string& content, const std::string& url, const std::string& method,
		const std::string& param, bool success, const std::string& failReason,
		const std::string& ip = std::string(), const std::string& userAgent = std::string());

	/**
	 * Add a bill log (data tracer of the remote service).
	 * @param payload: login identity, the operator id and name are taken from it
	 * @param businessType: bill type, 6 waybill, 7 order, 8 pay order, 10 oil card
	 * @param businessId: bill id
	 * @param operateType: operate type, 1 save, 2 update, 3 delete, 4 audit
	 * @param operateContent: operation content
	 * @param extraData: extra information as a json text
	 * @param diff: changed fields as a diff text
	 * @param ip: request ip address, empty when it is unknown
	 * @param userAgent: browser user agent, empty when it is unknown
	 */
	void addDataTracerLog(const PayloadDTO& payload, int32_t businessType, uint64_t businessId,
		int32_t operateType, const std::string& operateContent,
		const std::string& extraData = std::string(), const std::string& diff = std::string(),
		const std::string& ip = std::string(), const std::string& userAgent = std::string());
};

#endif // !_SYSTEM_LOG_SERVICE_H_
