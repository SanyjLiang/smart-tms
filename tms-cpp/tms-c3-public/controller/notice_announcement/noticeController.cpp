/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:54:02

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
#include "stdafx.h"
#include "noticeController.h"
#include "../../service/noticeService.h"
#ifdef LINUX
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#else
#include <winsock2.h>
#include <ws2tcpip.h>
#endif
#include "oatpp/network/tcp/Connection.hpp"
#include "oatpp/web/protocol/http/incoming/Request.hpp"

namespace {
	// 取客户端IP：优先代理头，其次TCP对端地址
	std::string getClientIp(const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request)
	{
		auto ip = request->getHeader("X-Real-IP");
		if (!ip) ip = request->getHeader("X-Forwarded-For");
		if (ip) {
			std::string s = ip->c_str();
			auto comma = s.find(',');
			if (comma != std::string::npos) s = s.substr(0, comma);
			return s;
		}
		auto conn = std::dynamic_pointer_cast<oatpp::network::tcp::Connection>(request->getConnection());
		if (!conn) return "";
		sockaddr_storage addr{};
#ifdef LINUX
		socklen_t len = sizeof(addr);
		if (getpeername(conn->getHandle(), (sockaddr*)&addr, &len) != 0) return "";
#else
		int len = sizeof(addr);
		if (getpeername((SOCKET)conn->getHandle(), (sockaddr*)&addr, &len) != 0) return "";
#endif
		char buf[INET6_ADDRSTRLEN] = { 0 };
		void* src = (addr.ss_family == AF_INET6)
			? (void*)&((sockaddr_in6*)&addr)->sin6_addr
			: (void*)&((sockaddr_in*)&addr)->sin_addr;
		inet_ntop(addr.ss_family, src, buf, sizeof(buf));
		return buf;
	}
	// 取User-Agent
	std::string getUserAgent(const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request)
	{
		auto ua = request->getHeader("User-Agent");
		return ua ? std::string(ua->c_str()) : std::string();
	}
}

noticePageJsonVO::Wrapper noticeController::executeQueryAll(const noticePageQuery::Wrapper& query, const PayloadDTO& payload)
{
	int32_t pushType = *(query->noticePushType);
	auto jv = noticePageJsonVO::createShared();
	//端类型非法
	if (pushType <= 0 || pushType > 2) {
		jv->init(nullptr, RS_PARAMS_INVALID);
		return jv;
	}
	//公告类型非法（可选参数，仅传值时校验）
	if (query->noticeTypeId && (*(query->noticeTypeId) < 1 || *(query->noticeTypeId) > 2)) {
		jv->init(nullptr, RS_PARAMS_INVALID);
		return jv;
	}
	//查询参数非法
	int64_t pageIdx = *(query->pageIndex);
	int64_t pageSize = *(query->pageSize);
	if (pageIdx <= 0 || pageIdx > 100 || pageSize <= 0 || pageSize > 100) {
		jv->init(nullptr, RS_PARAMS_INVALID);
		return jv;
	}
	//调用服务层查询结果
	auto result = noticeService().listAll(query, payload);
	jv->success(result);
	return jv;
}

noticeJsonVO::Wrapper noticeController::executeQueryOne(const noticeQuery::Wrapper& query, const PayloadDTO& payload, const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request)
{
	auto jv = noticeJsonVO::createShared();
	//通知id非法
	if (!query->noticeId || *(query->noticeId) <= 0) {
		jv->init(nullptr, RS_PARAMS_INVALID);
		return jv;
	}
	//调用服务层查询结果
	auto res = noticeService().getById(query, payload, getClientIp(request), getUserAgent(request));
	jv->success(res);
	return jv;
}