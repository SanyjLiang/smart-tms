#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/12/09 20:32:13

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
#ifndef _OTHERCOMMPONENT_H_
#define _OTHERCOMMPONENT_H_
#include "AbstractComponentReg.h"
#include "oatpp/web/client/HttpRequestExecutor.hpp"
#include "oatpp/network/tcp/client/ConnectionProvider.hpp"
#include <cstdlib>
#include <string>

/**
 * Registration of other Oatpp components.
 * External definitions can be added here for future component extensions.
 */
class OtherComponent : public AbstractComponentReg
{
	// Request executor of the J2 system log service.
	// The shared team address can be overridden at deployment time.
	OATPP_CREATE_COMPONENT(std::shared_ptr<oatpp::web::client::HttpRequestExecutor>, j2LogApiExecutor)("j2-log", [] {
		const char* hostEnv = std::getenv("TMS_J2_LOG_HOST");
		const char* portEnv = std::getenv("TMS_J2_LOG_PORT");
		const std::string host = (hostEnv && *hostEnv) ? hostEnv : "106.15.76.149";
		v_uint16 port = 9004;
		if (portEnv && *portEnv)
		{
			char* end = nullptr;
			const auto value = std::strtoul(portEnv, &end, 10);
			if (end && *end == '\0' && value > 0 && value <= 65535)
			{
				port = static_cast<v_uint16>(value);
			}
		}
		auto connectionProvider = oatpp::network::tcp::client::ConnectionProvider::createShared({ host.c_str(), port });
		return oatpp::web::client::HttpRequestExecutor::createShared(connectionProvider);
		}());

};

#endif // _OTHERCOMMPONENT_H_