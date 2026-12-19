#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/13 11:40:00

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
#ifndef _FILESTORAGECONFIG_H_
#define _FILESTORAGECONFIG_H_

#include <string>

#include "NacosClient.h"
#include "ServerInfo.h"
#include "YamlHelper.h"

/**
 * Address of the FastDFS nginx server (fastdfs.nginx-servers).
 *
 * The address is maintained by the platform side in third-services.yaml, so it is
 * read from there instead of being written into the business code:
 * linux reads the dataId from nacos, windows reads ./conf/third-services.yaml.
 * The result is cached after the first successful read.
 */
inline const std::string& resolveFastDfsNginxServer()
{
	static const std::string server = []() -> std::string
	{
		try
		{
#ifdef LINUX
			NacosClient ns(ServerInfo::getInstance().getNacosAddr(), ServerInfo::getInstance().getNacosNs(),
			               ServerInfo::getInstance().getNacosUser(), ServerInfo::getInstance().getNacosPwd());
			auto cfg = ns.getConfig("third-services.yaml");
#else
			NacosClient ns(ServerInfo::getInstance().getNacosAddr(), ServerInfo::getInstance().getNacosNs());
			auto cfg = ns.getConfig("./conf/third-services.yaml");
#endif
			std::string value = YamlHelper().getString(&cfg, "fastdfs.nginx-servers");
			if (!value.empty())
			{
				return value;
			}
		}
		catch (...)
		{
			// Fall through to the local default below
		}
		return std::string("127.0.0.1:8888");
	}();
	return server;
}

#endif // !_FILESTORAGECONFIG_H_
