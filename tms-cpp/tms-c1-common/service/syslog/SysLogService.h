#ifndef _SYS_LOG_SERVICE_H_
#define _SYS_LOG_SERVICE_H_

#include "SysLogApiClient.h"
#include "SysLogConfig.h"
#include "SysLogMessages.h"

#include "domain/dto/PayloadDTO.h"
#include "domain/vo/BaseJsonVO.h"

#include "oatpp/core/data/mapping/ObjectMapper.hpp"
#include "oatpp/core/macro/component.hpp"
#include "oatpp/web/client/HttpRequestExecutor.hpp"
#include "oatpp/web/protocol/http/incoming/Request.hpp"

#include <cstdint>
#include <iostream>
#include <string>

/**
 * Writes one operation log to the Java syslog service.
 *
 * write() never throws and never changes the business result: every failure
 * (connection refused, timeout, bad response, bad payload ...) is printed to
 * std::cerr and swallowed.
 */
class SysLogService
{
private:
	typedef oatpp::web::protocol::http::incoming::Request IncomingRequest;

	static std::string getHeader(const std::shared_ptr<IncomingRequest>& request, const char* name)
	{
		if (!request) return std::string();
		auto value = request->getHeader(name);
		if (!value) return std::string();
		return std::string(value->c_str());
	}

	static v_int64 toInt64(const std::string& text)
	{
		if (text.empty()) return 0;
		try {
			return std::stoll(text);
		}
		catch (...) {
			return 0;
		}
	}

	static void truncate(std::string& value, size_t maxLength)
	{
		if (value.size() > maxLength) value = value.substr(0, maxLength);
	}

public:
	static void write(const PayloadDTO& payload,
		const std::shared_ptr<IncomingRequest>& request,
		const oatpp::String& module,
		const oatpp::String& content,
		const oatpp::String& url,
		const oatpp::String& method,
		const oatpp::String& param,
		v_int32 successFlag,
		const oatpp::String& failReason = nullptr)
	{
		std::string urlText = url ? url->c_str() : "";
		try {
			std::string ip = getHeader(request, "X-Forwarded-For");
			size_t comma = ip.find(',');
			if (comma != std::string::npos) ip = ip.substr(0, comma);
			if (ip.empty()) ip = getHeader(request, "X-Real-IP");
			truncate(ip, 255);

			std::string userAgent = getHeader(request, "User-Agent");
			truncate(userAgent, 1000);

			std::string paramText = param ? param->c_str() : "";
			truncate(paramText, 2000);

			std::string failText = failReason ? failReason->c_str() : "";
			truncate(failText, 1000);

			auto dto = SysLogOperateLogDTO::createShared();
			dto->operateUserId = toInt64(payload.getId());
			dto->operateUserName = payload.getUsername();
			dto->enterpriseId = payload.getEnterpriseId();
			dto->module = module;
			dto->content = content;
			dto->url = url;
			dto->method = method;
			dto->param = paramText;
			dto->successFlag = successFlag;
			dto->failReason = failText;
			dto->ip = ip;
			dto->userAgent = userAgent;

			// Registered in OtherComponent.hpp under the name "syslog".
			OATPP_COMPONENT(std::shared_ptr<oatpp::web::client::HttpRequestExecutor>, executor, "syslog");
			OATPP_COMPONENT(std::shared_ptr<oatpp::data::mapping::ObjectMapper>, mapper);

			auto client = SysLogApiClient::createShared(executor, mapper);
			auto response = client->addOperateLog(dto);
			if (!response) {
				std::cerr << "[syslog] no response for " << urlText << std::endl;
				return;
			}
			if (response->getStatusCode() != 200) {
				auto errBody = response->readBodyToString();
				std::cerr << "[syslog] HTTP " << response->getStatusCode()
					<< " for " << urlText << " body=" << (errBody ? errBody->c_str() : "") << std::endl;
				return;
			}
			auto reply = response->readBodyToDto<Int64JsonVO::Wrapper>(mapper);
			if (!reply || !reply->code || *reply->code != 10000 || !reply->data || *reply->data <= 0) {
				std::cerr << "[syslog] rejected for " << urlText << std::endl;
			}
		}
		catch (const std::exception& e) {
			std::cerr << "[syslog] write failed for " << urlText << ": " << e.what() << std::endl;
		}
		catch (...) {
			std::cerr << "[syslog] write failed for " << urlText << ": unknown error" << std::endl;
		}
	}
};

#endif // !_SYS_LOG_SERVICE_H_
