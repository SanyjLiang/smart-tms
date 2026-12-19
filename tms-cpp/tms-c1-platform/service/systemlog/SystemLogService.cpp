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
#include "dao/systemlog/SyslogDictionaryDAO.h"
#include "service/systemlog/declarative/SystemLogApiClient.h"

#include <exception>
#include <string>

namespace
{
	// Name of the request executor component of the system log service
	const char* const J2_LOG_EXECUTOR = "j2-log";
	// Remote path of the bill log endpoint, used for the error message only
	const char* const J2_LOG_URL_TRACER = "/syslog/data/tracer/log/add";
	// Remote path of the operate log endpoint, used for the error message only
	const char* const J2_LOG_URL_OPERATE = "/syslog/operate-log/add";
	// The success code returned by the remote service
	const int32_t J2_LOG_SUCCESS_CODE = 10000;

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

	// The dictionary code is a numeric text, an invalid value becomes zero
	int32_t parseDictionaryCode(const std::string& value)
	{
		if (value.empty())
		{
			return 0;
		}
		try
		{
			return static_cast<int32_t>(std::stoll(value));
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
		case 6: return "运单";
		case 7: return "订单";
		case 8: return "付款单";
		case 9: return "收款单";
		case 10: return "油卡";
		default: return "其他";
		}
	}

	// Chinese description of the operate type, 1 save, 2 update, 3 delete, 4 audit
	std::string operateTypeDesc(int32_t operateType)
	{
		switch (operateType)
		{
		case 1: return "保存";
		case 2: return "更新";
		case 3: return "删除";
		case 4: return "审核";
		default: return "其他";
		}
	}

	// Chinese description of the operator type, 1 employee, 2 driver, 3 shipper, 4 system
	std::string operatorTypeDesc(int32_t operatorType)
	{
		switch (operatorType)
		{
		case 1: return "员工";
		case 2: return "司机";
		case 3: return "货主";
		case 4: return "系统";
		default: return "其他";
		}
	}
}

const char* const SystemLogService::DICT_KEY_BUSINESS_TYPE = "c1_test_syslog_business_type";
const char* const SystemLogService::DICT_KEY_OPERATE_TYPE = "c1_test_syslog_operate_type";

// Add a bill log, the bill type and the operate type are numeric codes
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
			const auto errorBody = response->readBodyToString();
			OATPP_LOGE("SystemLogService",
				"Add bill log failed, http status=%d, url=%s, body=%s",
				static_cast<int>(httpStatus), J2_LOG_URL_TRACER,
				errorBody ? errorBody->c_str() : "");
			return;
		}

		// The response body is not used by the caller, an unparsable body is ignored
		try
		{
			const auto remote = response->readBodyToDto<SystemLogJsonVOStringDTO::Wrapper>(mapper);
			if (remote && remote->code && remote->code.getValue(0) != J2_LOG_SUCCESS_CODE)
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
		// The bill log is not part of the business result, never break the caller
		OATPP_LOGE("SystemLogService", "Add bill log failed: %s", error.what());
	}
}

// Add a bill log, the bill type and the operate type are given by name
void SystemLogService::addDataTracerLog(const PayloadDTO& payload, const std::string& businessTypeName,
	int64_t businessId, const std::string& operateTypeName, const std::string& operateContent,
	const std::string& extraData, const std::string& diff, const std::string& ip, const std::string& userAgent)
{
	try
	{
		// The bill type and the operate type are maintained by the data dictionary
		SyslogDictionaryDAO dao;
		const auto business = dao.selectDictionaryValue(DICT_KEY_BUSINESS_TYPE, businessTypeName);
		const auto operation = dao.selectDictionaryValue(DICT_KEY_OPERATE_TYPE, operateTypeName);
		if (!business || !operation)
		{
			OATPP_LOGE("SystemLogService",
				"Dictionary entry not found, businessType=%s operateType=%s",
				businessTypeName.c_str(), operateTypeName.c_str());
			return;
		}

		auto body = DataTracerAddDTO::createShared();
		body->businessId = businessId;
		body->businessType = parseDictionaryCode(business->code);
		body->businessTypeDesc = business->name;
		body->operateType = parseDictionaryCode(operation->code);
		body->operateTypeDesc = operation->name;
		body->operateContent = operateContent;
		body->diff = diff;
		body->operatorId = parseOperatorId(payload.getId());
		body->operatorName = payload.getUsername();
		body->operatorType = payload.getUserType();
		body->operatorTypeDesc = payload.getUserTypeDesc();
		body->extraData = extraData;
		body->ip = ip;
		body->userAgent = userAgent;

		const std::string token = PayloadDTO::getTokenPrefix() + payload.getToken();
		API_CLIENT_CREATE(client, mapper, SystemLogApiClient, J2_LOG_EXECUTOR);
		const auto response = client->addDataTracerLog(token, body);

		const auto httpStatus = response->getStatusCode();
		if (httpStatus < 200 || httpStatus >= 300)
		{
			const auto errorBody = response->readBodyToString();
			OATPP_LOGE("SystemLogService",
				"Add bill log failed, http status=%d, url=%s, body=%s",
				static_cast<int>(httpStatus), J2_LOG_URL_TRACER,
				errorBody ? errorBody->c_str() : "");
			return;
		}

		// The response body is not used by the caller, an unparsable body is ignored
		try
		{
			const auto remote = response->readBodyToDto<SystemLogJsonVOStringDTO::Wrapper>(mapper);
			if (remote && remote->code && remote->code.getValue(0) != J2_LOG_SUCCESS_CODE)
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
		// The bill log is not part of the business result, never break the caller
		OATPP_LOGE("SystemLogService", "Add bill log failed: %s", error.what());
	}
}

// Add an operate log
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
			const auto errorBody = response->readBodyToString();
			OATPP_LOGE("SystemLogService",
				"Add operate log failed, http status=%d, url=%s, body=%s",
				static_cast<int>(httpStatus), J2_LOG_URL_OPERATE,
				errorBody ? errorBody->c_str() : "");
			return;
		}

		// The response body is not used by the caller, an unparsable body is ignored
		try
		{
			const auto remote = response->readBodyToDto<SystemLogJsonVOLongDTO::Wrapper>(mapper);
			if (remote && remote->code && remote->code.getValue(0) != J2_LOG_SUCCESS_CODE)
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
		// The operate log is not part of the business result, never break the caller
		OATPP_LOGE("SystemLogService", "Add operate log failed: %s", error.what());
	}
}
