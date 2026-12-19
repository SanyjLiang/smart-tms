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

#include <cstdlib>
#include <memory>
#include <stdexcept>
#include <string>

#include "NacosClient.h"
#include "ServerInfo.h"
#include "YamlHelper.h"
#include "oatpp/network/tcp/client/ConnectionProvider.hpp"
#include "oatpp/web/client/HttpRequestExecutor.hpp"

/**
 * Registration of other Oatpp components.
 * External definitions can be added here for future component extensions.
 */
class OtherComponent : public AbstractComponentReg
{
public:
	// #TIP: Add other component registration code below as needed

	/**
	 * HTTP request executor of the Java syslog service, qualifier "syslog".
	 * The service address is read from third-services.yaml.
	 */
	OATPP_CREATE_COMPONENT(std::shared_ptr<oatpp::web::client::HttpRequestExecutor>, syslog)("syslog", [] {

		#ifdef USE_NACOS
			NacosClient nacosClient(
				ServerInfo::getInstance().getNacosAddr(),
				ServerInfo::getInstance().getNacosNs(),
				ServerInfo::getInstance().getNacosUser(),
				ServerInfo::getInstance().getNacosPwd());
			YAML::Node config = nacosClient.getConfig("third-services.yaml");
		#else
			YAML::Node config = YAML::LoadFile("./conf/third-services.yaml");
		#endif

		YamlHelper yamlHelper;
		const std::string host = yamlHelper.getString(&config, "syslog.host");
		const std::string portText = yamlHelper.getString(&config, "syslog.port");
		if (host.empty() || portText.empty())
			throw std::runtime_error("syslog service config (syslog.host/syslog.port) is missing");

		const int port = std::atoi(portText.c_str());
		if (port <= 0 || port > 65535)
			throw std::runtime_error("syslog service port is invalid");

		std::shared_ptr<oatpp::network::tcp::client::ConnectionProvider> connectionProvider =
			oatpp::network::tcp::client::ConnectionProvider::createShared({
				host.c_str(),
				static_cast<v_uint16>(port),
				oatpp::network::Address::IP_4
			});

		return oatpp::web::client::HttpRequestExecutor::createShared(connectionProvider);
	}());
};

#endif // _OTHERCOMMPONENT_H_
