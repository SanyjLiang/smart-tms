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
#ifndef _SYSLOGAPICLIENT_H_
#define _SYSLOGAPICLIENT_H_

#include <cstdlib>
#include <string>

#include "oatpp/web/client/ApiClient.hpp"
#include "oatpp/web/client/HttpRequestExecutor.hpp"
#include "oatpp/network/tcp/client/ConnectionProvider.hpp"
#include "oatpp/parser/json/mapping/ObjectMapper.hpp"

#include "ApiHelper.h"
#include "NacosClient.h"
#include "ServerInfo.h"
#include "YamlHelper.h"
#include "domain/dto/syslog/DataTracerAddDTO.h"

/**
 * Declarative client of the syslog service (maintained by group j2).
 *
 * The syslog service is registered as an independent service, so this module
 * talks to it over HTTP instead of sharing its database. The host is bound to
 * the request executor, therefore every API_CALL only carries the request path.
 * SYSLOG_HOST / SYSLOG_PORT can override the address at runtime.
 */
class SyslogApiClient : public oatpp::web::client::ApiClient
{
public:
	// Default address of the syslog service (test environment)
	static constexpr const char* DEFAULT_HOST = "106.15.76.149";
	static constexpr v_uint16 DEFAULT_PORT = 9004;

public:
	// Return the shared client, the connection itself is opened on the first call
	static std::shared_ptr<SyslogApiClient> getInstance()
	{
		static std::shared_ptr<SyslogApiClient> instance = createClient();
		return instance;
	}

private:
	// Read syslog.host / syslog.port from the platform config (third-services.yaml).
	// The address is maintained by the platform side, so it must not be duplicated
	// as a hard coded value here; the constants below are only a fallback.
	static void resolveEndpointFromConfig(oatpp::String& host, v_uint16& port)
	{
#ifdef LINUX
		try
		{
			NacosClient ns(ServerInfo::getInstance().getNacosAddr(), ServerInfo::getInstance().getNacosNs(),
			               ServerInfo::getInstance().getNacosUser(), ServerInfo::getInstance().getNacosPwd());
			auto cfg = ns.getConfig("third-services.yaml");
			std::string cfgHost = YamlHelper().getString(&cfg, "syslog.host");
			std::string cfgPort = YamlHelper().getString(&cfg, "syslog.port");
			if (!cfgHost.empty()) {
				host = cfgHost.c_str();
			}
			if (!cfgPort.empty()) {
				port = static_cast<v_uint16>(std::stoi(cfgPort));
			}
		}
		catch (...)
		{
			// Keep the fallback endpoint when the config cannot be read
		}
#endif
	}

	static std::shared_ptr<SyslogApiClient> createClient()
	{
		oatpp::String host = DEFAULT_HOST;
		v_uint16 port = DEFAULT_PORT;

		resolveEndpointFromConfig(host, port);

		const char* envHost = std::getenv("SYSLOG_HOST");
		if (envHost != nullptr && *envHost != '\0') {
			host = envHost;
		}
		const char* envPort = std::getenv("SYSLOG_PORT");
		if (envPort != nullptr && *envPort != '\0') {
			port = static_cast<v_uint16>(std::stoi(envPort));
		}

		auto provider = oatpp::network::tcp::client::ConnectionProvider::createShared(
			oatpp::network::Address(host, port));
		auto executor = oatpp::web::client::HttpRequestExecutor::createShared(provider);
		auto mapper = oatpp::parser::json::mapping::ObjectMapper::createShared();
		return createShared(executor, mapper);
	}

#include OATPP_CODEGEN_BEGIN(ApiClient)

	API_CLIENT_INIT(SyslogApiClient)

	// Add one operation log of a business document (waybill etc.)
	// Note: the path has no leading slash, oatpp adds it while building the request URL
	API_CALL(API_M_POST, "syslog/data/tracer/log/add", addDataTracer,
		API_HANDLER_AUTN_HEADER,
		BODY_DTO(Object<DataTracerAddDTO>, dto))

#include OATPP_CODEGEN_END(ApiClient)
};

#endif // !_SYSLOGAPICLIENT_H_
