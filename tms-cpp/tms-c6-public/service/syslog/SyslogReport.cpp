/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/11 23:40:00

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
#include "SyslogReport.h"
#include "SyslogApiClient.h"
#include "domain/dto/syslog/SyslogResultDTO.h"

#include "oatpp/parser/json/mapping/ObjectMapper.hpp"

SyslogOperator syslogOperatorFromPayload(const PayloadDTO& payload)
{
	SyslogOperator op;
	op.id = payload.getId();
	op.name = payload.getUsername();
	op.token = payload.getToken();
	if (payload.getUserType() > 0)
	{
		op.type = payload.getUserType();
		op.typeDesc = payload.getUserTypeDesc();
	}
	else
	{
		op.type = SYSLOG_OPERATOR_SYSTEM;
	}
	return op;
}

void reportWaybillOperateLog(const SyslogOperator& op, int64_t businessId,
	const std::string& extraData, int operateType, const std::string& operateContent)
{
	try
	{
		auto dto = DataTracerAddDTO::createShared();
		dto->businessId = businessId;
		dto->businessType = SYSLOG_BIZ_TYPE_WAYBILL;
		dto->businessTypeDesc = ZH_WORDS_GETTER("syslog.biz-type.waybill");
		dto->operateType = operateType;
		dto->operateTypeDesc = ZH_WORDS_GETTER(operateType == SYSLOG_OPERATE_SAVE
			? "syslog.operate-type.save" : "syslog.operate-type.update");
		dto->operateContent = operateContent;

		// Record the real operator when a login session exists, otherwise mark it as system
		if (!op.id.empty()) {
			dto->operatorId = op.id;
		}
		if (!op.name.empty()) {
			dto->operatorName = op.name;
		}
		dto->operatorType = op.type;
		dto->operatorTypeDesc = op.typeDesc.empty()
			? ZH_WORDS_GETTER("syslog.operator-type.system") : op.typeDesc;

		if (!extraData.empty()) {
			dto->extraData = extraData;
		}

		// Forward the caller token when present; the syslog service does not check it for now
		oatpp::String token = op.token.empty() ? oatpp::String("")
			: oatpp::String("Bearer " + op.token);

		auto response = SyslogApiClient::getInstance()->addDataTracer(token, dto);
		const auto statusCode = response->getStatusCode();
		auto body = response->readBodyToString();
		if (statusCode != 200) {
			OATPP_LOGE("SyslogReport", "add-data-tracer failed, http=%d, body=%s",
				statusCode, body->c_str());
			return;
		}

		// The syslog service answers http 200 even when it rejects the request,
		// the real result travels in the body: 10000 success, 9995 bad parameters,
		// 9994 server error. Checking only the http status would silently drop logs.
		auto mapper = oatpp::parser::json::mapping::ObjectMapper::createShared();
		auto result = mapper->readFromString<oatpp::Object<SyslogResultDTO>>(body);
		if (!result) {
			OATPP_LOGE("SyslogReport", "add-data-tracer returned an empty body");
			return;
		}
		if (result->code.getValue(0) != 10000) {
			OATPP_LOGE("SyslogReport", "add-data-tracer rejected, code=%d, message=%s",
				static_cast<int>(result->code.getValue(0)),
				result->message ? result->message->c_str() : "");
		}
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("SyslogReport", "add-data-tracer exception: %s", e.what());
	}
	catch (...)
	{
		OATPP_LOGE("SyslogReport", "add-data-tracer unknown exception");
	}
}
