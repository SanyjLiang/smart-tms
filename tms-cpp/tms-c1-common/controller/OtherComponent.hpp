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
#include "service/dataSelection/ZoneLogConnectionProvider.h"
#include "oatpp/network/tcp/client/ConnectionProvider.hpp"
#include "oatpp/web/client/HttpRequestExecutor.hpp"


#include "../service/syslog/SysLogConfig.h"
#include "../service/syslog/SysLogRequestExecutor.h"
#include "oatpp/web/client/HttpRequestExecutor.hpp"
#include "oatpp/network/tcp/client/ConnectionProvider.hpp"
/**
 * Registration of other Oatpp components.
 * External definitions can be added here for future component extensions.
 */
class OtherComponent : public AbstractComponentReg
{
    OATPP_CREATE_COMPONENT(std::shared_ptr<oatpp::web::client::HttpRequestExecutor>, zoneLogExecutor)("zone-syslog", [] {
        return oatpp::web::client::HttpRequestExecutor::createShared(std::make_shared<ZoneLogConnectionProvider>());
    }());
	// #TIP: Add other component registration code below as needed
	// 定义一个RequestExecutor组件用于发送api请求
	OATPP_CREATE_COMPONENT(std::shared_ptr<oatpp::web::client::HttpRequestExecutor>, syslogApiExecutor)("syslog-api", [] {
		auto connectionProvider = oatpp::network::tcp::client::ConnectionProvider::createShared({ "106.15.76.149", 9004 });
		return oatpp::web::client::HttpRequestExecutor::createShared(connectionProvider);
		}());
	
    /*OATPP_CREATE_COMPONENT(
        std::shared_ptr<oatpp::web::client::HttpRequestExecutor>, syslogExecutor
    )("syslog", [] {
        auto provider = oatpp::network::tcp::client::ConnectionProvider::createShared(
            { "106.15.76.149", 9004 });
        return oatpp::web::client::HttpRequestExecutor::createShared(provider);
        }());*/
	// HttpRequestExecutor of the Java syslog service, injected by SysLogService.
	// The address is configured in service/syslog/SysLogConfig.h only.
	OATPP_CREATE_COMPONENT(std::shared_ptr<oatpp::web::client::HttpRequestExecutor>, syslogExecutor)("syslog", [] {
		auto connectionProvider = oatpp::network::tcp::client::ConnectionProvider::createShared(
			oatpp::network::Address(syslog::kHost, syslog::kPort, oatpp::network::Address::IP_4));
		return std::make_shared<syslog::SysLogRequestExecutor>(connectionProvider, syslog::kContextPath);
		}());
};

#endif // _OTHERCOMMPONENT_H_
