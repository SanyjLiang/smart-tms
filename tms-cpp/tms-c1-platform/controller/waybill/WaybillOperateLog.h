#pragma once
#ifndef _WAYBILL_OPERATE_LOG_H_
#define _WAYBILL_OPERATE_LOG_H_

#include "../../stdafx.h"
#include "../ApiDeclarativeServicesHelper.h"
#include <cstdint>
#include <string>

namespace waybill_log
{
	constexpr int BUSINESS_TYPE_WAYBILL = 6;
	constexpr int OPERATE_TYPE_SAVE = 1;
	constexpr int OPERATE_TYPE_UPDATE = 2;
	constexpr int OPERATE_TYPE_DELETE = 3;
	constexpr int OPERATE_TYPE_AUDIT = 4;
	constexpr int OPERATOR_TYPE_EMPLOYEE = 1;

	inline std::string getOperateTypeDesc(int operateType)
	{
		switch (operateType)
		{
		case OPERATE_TYPE_SAVE:   return std::string(ZH_WORDS_GETTER("syslog.operate-type.save"));
		case OPERATE_TYPE_UPDATE: return std::string(ZH_WORDS_GETTER("syslog.operate-type.update"));
		case OPERATE_TYPE_DELETE: return std::string(ZH_WORDS_GETTER("syslog.operate-type.delete"));
		case OPERATE_TYPE_AUDIT:  return std::string(ZH_WORDS_GETTER("syslog.operate-type.audit"));
		default:                  return "";
		}
	}

	inline void logWaybillOperate(int64_t waybillId,
		const PayloadDTO& payload,
		int operateType,
		const std::string& operateContent,
		const std::string& waybillNumber)
	{
		try
		{
			API_CLIENT_CREATE(client, objectMapper, SyslogApiClient, "syslog-api");

			auto dto = DataTracerDTO::createShared();
			dto->businessId = waybillId;
			dto->businessType = BUSINESS_TYPE_WAYBILL;
			dto->businessTypeDesc = ZH_WORDS_GETTER("syslog.business-type.waybill");
			dto->operateType = operateType;
			dto->operateTypeDesc = getOperateTypeDesc(operateType);
			dto->operateContent = operateContent;
			dto->operatorType = OPERATOR_TYPE_EMPLOYEE;
			dto->operatorTypeDesc = ZH_WORDS_GETTER("syslog.operator-type.employee");
			dto->operatorName = payload.getUsername();
			if (!waybillNumber.empty())
				dto->extraData = "{\"waybill_no\":\"" + waybillNumber + "\"}";

			auto resp = client->addOperateRecord(dto);
			if (!resp || resp->getStatusCode() != 200)
			{
				OATPP_LOGE("Waybill", "syslog log failed, status=%d",
					resp ? resp->getStatusCode() : -1);
			}
			else
			{
				OATPP_LOGI("Waybill", "syslog ok: businessId=%lld operateType=%d content=%s",
					(long long)waybillId, operateType, operateContent.c_str());
			}
		}
		catch (const std::exception& e)
		{
			OATPP_LOGE("WaybillController", "logWaybillOperate failed: %s", e.what());
		}
	}

}

#endif // !_WAYBILL_OPERATE_LOG_H_
