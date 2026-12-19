/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/12/11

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
	// 系统日志服务的请求执行器组件名与接口路径
	const char* const J2_LOG_EXECUTOR = "j2-log";
	const char* const J2_LOG_URL_OPERATE = "/syslog/operate-log/add";
	const char* const J2_LOG_URL_TRACER = "/syslog/data/tracer/log/add";

	// 解析凭证中的十进制操作人ID，非法值回退为 0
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

	// 单据类型中文描述，对应系统日志原型中的枚举定义
	std::string billTypeDesc(int32_t businessType)
	{
		switch (businessType)
		{
		case 1: return u8"货主";
		case 2: return u8"车辆";
		case 3: return u8"司机";
		case 4: return u8"车队";
		case 5: return u8"挂车";
		case 6: return u8"运单";
		case 7: return u8"订单";
		case 8: return u8"付款单";
		case 9: return u8"收款单";
		case 10: return u8"油卡";
		case 11: return u8"ETC";
		case 12: return u8"合同";
		default: return u8"其他";
		}
	}

	// 操作类型中文描述：1保存，2更新，3删除，4审核
	std::string operateTypeDesc(int32_t operateType)
	{
		switch (operateType)
		{
		case 1: return u8"保存";
		case 2: return u8"更新";
		case 3: return u8"删除";
		case 4: return u8"审核";
		default: return u8"其他";
		}
	}

	// 操作人类型中文描述：1员工，2司机，3货主，4系统
	std::string operatorTypeDesc(int32_t operatorType)
	{
		switch (operatorType)
		{
		case 1: return u8"员工";
		case 2: return u8"司机";
		case 3: return u8"货主";
		case 4: return u8"系统";
		default: return u8"其他";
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
		// 调用方不依赖响应体内容，解析失败时直接忽略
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
			// 日志已发送，响应体解析异常时忽略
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
		// 调用方不依赖响应体内容，解析失败时直接忽略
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
			// 日志已发送，响应体解析异常时忽略
		}
	}
	catch (const std::exception& error)
	{
		OATPP_LOGE("SystemLogService", "Add bill log failed: %s", error.what());
	}
}
