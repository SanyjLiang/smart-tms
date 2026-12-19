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
#include "stdafx.h"
#include "SystemLogService.h"

#include "controller/ApiDeclarativeServicesHelper.h"
#include <exception>

namespace
{
	// Name of the request executor component of the system log service
	const char* const J2_LOG_EXECUTOR = "j2-log";
	const char* const J2_LOG_URL_OPERATE = "/syslog/operate-log/add";
	const char* const J2_LOG_URL_TRACER = "/syslog/data/tracer/log/add";

	// The operator id of the token is a decimal text, an invalid value becomes zero
	int64_t parseOperatorId(const std::string& value)
	{
		if (value.empty())
		{
			return 0;
		}
		try
		{
			return std::stoll(value);
		}
		catch (const std::exception&)
		{
			return 0;
		}
	}

	// Chinese description of the bill type, see the prototype of the system log pages
	std::string billTypeDesc(int32_t businessType)
	{
		switch (businessType)
		{
		case 6: return u8"\u8FD0\u5355";
		case 7: return u8"\u8BA2\u5355";
		case 8: return u8"\u4ED8\u6B3E\u5355";
		case 9: return u8"\u6536\u6B3E\u5355";
		case 10: return u8"\u6CB9\u5361";
		default: return u8"\u5176\u4ED6";
		}
	}

	// Chinese description of the operate type, 1 save, 2 update, 3 delete, 4 audit
	std::string operateTypeDesc(int32_t operateType)
	{
		switch (operateType)
		{
		case 1: return u8"\u4FDD\u5B58";
		case 2: return u8"\u66F4\u65B0";
		case 3: return u8"\u5220\u9664";
		case 4: return u8"\u5BA1\u6838";
		default: return u8"\u5176\u4ED6";
		}
	}

	// Chinese description of the operator type, 1 employee, 2 driver, 3 shipper, 4 system
	std::string operatorTypeDesc(int32_t operatorType)
	{
		switch (operatorType)
		{
		case 1: return u8"\u5458\u5DE5";
		case 2: return u8"\u53F8\u673A";
		case 3: return u8"\u8D27\u4E3B";
		case 4: return u8"\u7CFB\u7EDF";
		default: return u8"\u5176\u4ED6";
		}
	}
}

void SystemLogService::addOperateLog(const PayloadDTO& payload, const std::string& module,
	const std::string& content, const std::string& url, const std::string& method,
	const std::string& param, bool success, const std::string& failReason,
	const std::string& ip, const std::string& userAgent)
{
	try
	{
		auto body = OperateLogAddDTO::createShared();
		body->operateUserId = parseOperatorId(payload.getId());
		body->operateUserName = payload.getUsername();
		body->enterpriseId = payload.getEnterpriseId();
		body->module = module;
		body->content = content;
		body->url = url;
		body->method = method;
		body->param = param;
		body->successFlag = success ? 1 : 0;
		body->failReason = failReason;
		body->ip = ip;
		body->userAgent = userAgent;

		const std::string token = PayloadDTO::getTokenPrefix() + payload.getToken();
		API_CLIENT_CREATE(client, mapper, SystemLogApiClient, J2_LOG_EXECUTOR);
		const auto response = client->addOperateLog(token, body);
		const auto httpStatus = response->getStatusCode();

		if (httpStatus < 200 || httpStatus >= 300)
		{
			auto errorBody = response->readBodyToString();
			OATPP_LOGE("SystemLogService", "Add operate log failed, http status=%d, url=%s, body=%s",
				static_cast<int>(httpStatus), J2_LOG_URL_OPERATE,
				errorBody ? errorBody->c_str() : "");
			return;
		}
		// The response body is not used by the caller, ignore an unparsable body
		try
		{
			auto remote = response->readBodyToDto<SystemLogJsonVOLongDTO::Wrapper>(mapper);
			if (remote && remote->code && remote->code.getValue(0) != 10000)
			{
				OATPP_LOGE("SystemLogService", "Add operate log rejected, code=%d message=%s",
					remote->code.getValue(0), remote->message ? remote->message->c_str() : "");
			}
		}
		catch (const std::exception&)
		{
			// The log has been stored, the response body can not be parsed, ignore it
		}
	}
	catch (const std::exception& error)
	{
		OATPP_LOGE("SystemLogService", "Add operate log failed: %s", error.what());
	}
}

void SystemLogService::addDataTracerLog(const PayloadDTO& payload, int32_t businessType,
	uint64_t businessId, int32_t operateType, const std::string& operateContent,
	const std::string& extraData, const std::string& diff,
	const std::string& ip, const std::string& userAgent)
{
	try
	{
		auto body = DataTracerAddDTO::createShared();
		body->businessId = static_cast<v_int64>(businessId);
		body->businessType = businessType;
		body->businessTypeDesc = billTypeDesc(businessType);
		body->operateType = operateType;
		body->operateTypeDesc = operateTypeDesc(operateType);
		body->operateContent = operateContent;
		body->diff = diff;
		body->operatorId = parseOperatorId(payload.getId());
		body->operatorName = payload.getUsername();
		body->operatorType = payload.getUserType();
		body->operatorTypeDesc = payload.getUserTypeDesc().empty()
			? operatorTypeDesc(payload.getUserType())
			: payload.getUserTypeDesc();
		body->extraData = extraData;
		body->ip = ip;
		body->userAgent = userAgent;

		const std::string token = PayloadDTO::getTokenPrefix() + payload.getToken();
		API_CLIENT_CREATE(client, mapper, SystemLogApiClient, J2_LOG_EXECUTOR);
		const auto response = client->addDataTracerLog(token, body);
		const auto httpStatus = response->getStatusCode();
		if (httpStatus < 200 || httpStatus >= 300)
		{
			auto errorBody = response->readBodyToString();
			OATPP_LOGE("SystemLogService", "Add bill log failed, http status=%d, url=%s, body=%s",
				static_cast<int>(httpStatus), J2_LOG_URL_TRACER,
				errorBody ? errorBody->c_str() : "");
			return;
		}
		// The response body is not used by the caller, ignore an unparsable body
		try
		{
			auto remote = response->readBodyToDto<SystemLogJsonVOStringDTO::Wrapper>(mapper);
			if (remote && remote->code && remote->code.getValue(0) != 10000)
			{
				OATPP_LOGE("SystemLogService", "Add bill log rejected, code=%d message=%s",
					remote->code.getValue(0), remote->message ? remote->message->c_str() : "");
			}
		}
		catch (const std::exception&)
		{
			// The log has been stored, the response body can not be parsed, ignore it
		}
	}
	catch (const std::exception& error)
	{
		OATPP_LOGE("SystemLogService", "Add bill log failed: %s", error.what());
	}
}
