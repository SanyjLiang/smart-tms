/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/27 20:15:00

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
#include "WaybillController.h"
#include "../../service/waybill/WaybillService.h"
#include "../ApiDeclarativeServicesHelper.h"   // API_CLIENT_CREATE + SyslogApiClient
#include "SimpleDateTimeFormat.h"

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

#include <exception>
#include <sstream>
#include <string>

namespace {
	// Client ip of the caller: proxy headers first, then the TCP peer address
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

	// Browser User-Agent of the caller
	std::string getUserAgent(const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request)
	{
		auto ua = request->getHeader("User-Agent");
		return ua ? std::string(ua->c_str()) : std::string();
	}

	// Service result code -> readable failure reason, used by the operation log
	const char* resultText(int64_t ret)
	{
		switch (ret)
		{
		case WAYBILL_RESULT_NOT_FOUND:     return "waybill or loading/unloading record not found";
		case WAYBILL_RESULT_LOCKED:        return "waybill is cancelled or locked";
		case WAYBILL_RESULT_PARAM_INVALID: return "business parameter validation failed";
		case WAYBILL_RESULT_DUPLICATED:    return "record already exists";
		case WAYBILL_RESULT_DB_FAILED:     return "database operation failed";
		default:                           return "unknown business failure";
		}
	}

	// JWT payload user id -> int64, 0 when the claim is absent or malformed
	int64_t parseUserId(const std::string& id)
	{
		if (id.empty()) return 0;
		try
		{
			return std::stoll(id);
		}
		catch (...)
		{
			return 0;
		}
	}

	// ---------------------------------------------------------------------
	// Java syslog reporting
	// Every non GET interface calls two services:
	//   POST /syslog/operate-log/add       one record per request
	//   POST /syslog/data/tracer/log/add   one record per changed document
	// Neither call may break the business flow, every error is only printed.
	// ---------------------------------------------------------------------

	// DataTracer business document types
	constexpr int32_t BUSINESS_TYPE_WAYBILL = 1;
	constexpr int32_t BUSINESS_TYPE_VOUCHER = 2;
	// DataTracer operate types: 1 save, 2 update, 3 delete, 4 audit
	constexpr int32_t OPERATE_TYPE_SAVE = 1;
	constexpr int32_t OPERATE_TYPE_UPDATE = 2;

	// Everything one request has to report to the syslog service
	struct LogMeta
	{
		// operator log
		std::string url;
		std::string method;
		std::string content;
		std::string param;
		std::string ip;
		std::string userAgent;
		// data tracer
		int64_t businessId = 0;
		int32_t businessType = BUSINESS_TYPE_VOUCHER;
		std::string businessTypeDesc = "waybill load/unload voucher";
		int32_t operateType = OPERATE_TYPE_UPDATE;
		std::string operateTypeDesc = "update";
		std::string diff;
		std::string extraData;
	};

	// The syslog columns have length limits, longer text is rejected by Java
	std::string truncate(const std::string& text, size_t maxLen)
	{
		return text.size() <= maxLen ? text : text.substr(0, maxLen);
	}

	// Serialize the request body into the "param" column, never throws
	template <typename T>
	std::string toJson(const std::shared_ptr<oatpp::data::mapping::ObjectMapper>& mapper, const T& dto)
	{
		if (!mapper || !dto) return std::string();
		try
		{
			auto text = mapper->writeToString(dto);
			return text ? std::string(text->c_str()) : std::string();
		}
		catch (...)
		{
			return std::string();
		}
	}

	// Ids without a DataTracer column are carried in the extraData JSON string
	std::string buildExtraData(int64_t waybillId, int32_t type, int64_t voucherId)
	{
		std::ostringstream oss;
		oss << "{\"waybillId\":" << waybillId;
		if (type > 0) oss << ",\"type\":" << type;
		if (voucherId > 0) oss << ",\"voucherId\":" << voucherId;
		oss << "}";
		return oss.str();
	}

	// Caller side fields shared by all three write interfaces
	void fillCallerInfo(LogMeta& meta, const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request)
	{
		if (!request) return;
		meta.ip = truncate(getClientIp(request), 100);
		meta.userAgent = truncate(getUserAgent(request), 900);
	}

	// Changed field names of a load/unload update, used as the diff text
	std::string describeVoucherChange(const ModifyLoadUnloadDTO::Wrapper& dto)
	{
		std::string fields;
		auto append = [&fields](const char* name) {
			if (!fields.empty()) fields += ",";
			fields += name;
		};
		if (dto->attachment) append("attachment");
		if (dto->sceneAttachment) append("sceneAttachment");
		if (dto->poundListAttachment) append("poundListAttachment");
		if (dto->location) append("location");
		if (dto->longitude) append("longitude");
		if (dto->latitude) append("latitude");
		if (dto->poundWeight) append("poundWeight");
		if (dto->operateTime) append("operateTime");
		if (fields.empty()) fields = "(none)";
		return fields;
	}

	// POST /syslog/operate-log/add: one record per request, success or not
	void sendOperatorLog(const PayloadDTO& payload, const LogMeta& meta, bool success, const char* failReason)
	{
		try
		{
			API_CLIENT_CREATE(client, mapper, SyslogApiClient, "syslog");

			auto body = OperatorLogAddDTO::createShared();
			body->operateUserId = parseUserId(payload.getId());
			body->operateUserName = payload.getUsername();
			body->enterpriseId = payload.getEnterpriseId();
			body->module = "waybill";
			body->content = truncate(meta.content, 500);
			body->url = truncate(meta.url, 100);
			body->method = meta.method;
			body->successFlag = success ? 1 : 0;
			body->failReason = failReason;
			body->param = meta.param;
			body->ip = meta.ip;
			body->userAgent = meta.userAgent;

			client->addOperatorLog(payload.getToken(), body);
		}
		catch (const std::exception& e)
		{
			OATPP_LOGE("Waybill", "add operator log failed: %s", e.what());
		}
		catch (...)
		{
			OATPP_LOGE("Waybill", "add operator log failed: unknown error");
		}
	}

	// POST /syslog/data/tracer/log/add: one record per changed business document
	void sendDataTracer(const PayloadDTO& payload, const LogMeta& meta)
	{
		// Nothing was persisted, so there is no document change to trace
		if (meta.businessId <= 0) return;

		try
		{
			API_CLIENT_CREATE(client, mapper, SyslogApiClient, "syslog");

			auto body = DataTracerDTO::createShared();
			body->businessId = meta.businessId;
			body->businessType = meta.businessType;
			body->businessTypeDesc = meta.businessTypeDesc;
			body->operateType = meta.operateType;
			body->operateTypeDesc = meta.operateTypeDesc;
			body->operateContent = truncate(meta.content, 500);
			body->diff = truncate(meta.diff, 1000);
			body->operatorId = parseUserId(payload.getId());
			body->operatorName = payload.getUsername();
			body->operatorType = payload.getUserType();
			body->operatorTypeDesc = payload.getUserTypeDesc();
			body->extraData = meta.extraData;
			body->ip = meta.ip;
			body->userAgent = meta.userAgent;

			client->saveOperateRecord(payload.getToken(), body);
		}
		catch (const std::exception& e)
		{
			OATPP_LOGE("Waybill", "add data tracer failed: %s", e.what());
		}
		catch (...)
		{
			OATPP_LOGE("Waybill", "add data tracer failed: unknown error");
		}
	}

	// Report one request: the operator log always, the data tracer only when a
	// document really changed.
	void writeSyslog(const PayloadDTO& payload, const LogMeta& meta, bool success, const char* failReason)
	{
		sendOperatorLog(payload, meta, success, failReason);
		if (success) sendDataTracer(payload, meta);
	}
}

WaybillDetailJsonVO::Wrapper WaybillController::execQueryWaybillDetail(
	const WaybillDetailQuery::Wrapper& query, const PayloadDTO& payload)
{
	auto jvo = WaybillDetailJsonVO::createShared();

	// Parameter validation: the waybill id is required and must be a positive number
	if (!query || !query->waybillId || query->waybillId.getValue(0) == 0)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = "waybillId is required and must be a positive integer";
		return jvo;
	}

	try
	{
		WaybillService service;
		auto result = service.queryWaybillDetail(query->waybillId.getValue(0), payload);
		if (!result)
		{
			jvo->init(nullptr, RS_PARAMS_INVALID);
			jvo->message = "waybill not found";
			return jvo;
		}
		jvo->success(result);
	}
	catch (const std::exception& e)
	{
		jvo->init(nullptr, RS_SERVER_ERROR);
		jvo->message = e.what();
	}
	catch (...)
	{
		jvo->init(nullptr, RS_SERVER_ERROR);
	}

	return jvo;
}

LoadUnloadRecordListJsonVO::Wrapper WaybillController::execQueryLoadUnloadRecordList(
	const LoadUnloadRecordListQuery::Wrapper& query)
{
	auto jvo = LoadUnloadRecordListJsonVO::createShared();

	// Parameter validation: the waybill id is required and must be a positive number
	if (!query || !query->waybillId || query->waybillId.getValue(0) == 0)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = "waybillId is required and must be a positive integer";
		return jvo;
	}

	try
	{
		WaybillService service;
		auto result = service.queryLoadUnloadRecordList(query);

		// The service returns null when the waybill does not exist
		if (!result)
		{
			jvo->init(nullptr, RS_PARAMS_INVALID);
			jvo->message = "waybill not found";
			return jvo;
		}

		jvo->success(result);
	}
	catch (const std::exception& e)
	{
		jvo->init(nullptr, RS_SERVER_ERROR);
		jvo->message = e.what();
	}
	catch (...)
	{
		jvo->init(nullptr, RS_SERVER_ERROR);
	}

	return jvo;
}

LoadUnloadDetailJsonVO::Wrapper WaybillController::execQueryLoadUnloadDetail(
	const LoadUnloadDetailQuery::Wrapper& query)
{
	auto jvo = LoadUnloadDetailJsonVO::createShared();

	// Parameter validation: the voucher id is required and must be a positive number
	if (!query || !query->voucherId || query->voucherId.getValue(0) == 0)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = "voucherId is required and must be a positive integer";
		return jvo;
	}

	try
	{
		WaybillService service;
		auto result = service.queryLoadUnloadDetail(
			static_cast<int64_t>(query->voucherId.getValue(0)));
		if (!result)
		{
			jvo->init(nullptr, RS_PARAMS_INVALID);
			jvo->message = "loading/unloading record not found";
			return jvo;
		}
		jvo->success(result);
	}
	catch (const std::exception& e)
	{
		jvo->init(nullptr, RS_SERVER_ERROR);
		jvo->message = e.what();
	}
	catch (...)
	{
		jvo->init(nullptr, RS_SERVER_ERROR);
	}

	return jvo;
}

LoadUnloadEditJsonVO::Wrapper WaybillController::execAddLoadUnload(const AddLoadUnloadDTO::Wrapper& dto,
	const PayloadDTO& payload,
	const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request)
{
	auto jvo = LoadUnloadEditJsonVO::createShared();

	LogMeta meta;
	meta.url = "/app/common/waybill/add-load-unload";
	meta.method = "POST";
	meta.content = "add loading/unloading record";
	meta.operateType = OPERATE_TYPE_SAVE;
	meta.operateTypeDesc = "save";
	fillCallerInfo(meta, request);

	OATPP_COMPONENT(std::shared_ptr<oatpp::data::mapping::ObjectMapper>, objMapper);
	meta.param = toJson(objMapper, dto);

	// The c8 contract marks waybillId, type, attachment and operateTime as required
	if (!dto || !dto->waybillId || !dto->type
		|| !dto->attachment || dto->attachment->empty()
		|| !dto->operateTime || dto->operateTime->empty())
	{
		writeSyslog(payload, meta, false, "waybillId, type, attachment and operateTime are required");
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = "waybillId, type, attachment and operateTime are required";
		return jvo;
	}

	const int64_t waybillId = dto->waybillId.getValue(0);
	const int32_t type = dto->type.getValue(0);

	try
	{
		const int64_t voucherId = WaybillService().addVoucher(dto);
		if (voucherId <= 0)
		{
			writeSyslog(payload, meta, false, resultText(voucherId));
			jvo->init(nullptr, RS_PARAMS_INVALID);
			jvo->message = resultText(voucherId);
			return jvo;
		}

		// The response must carry the stored values, therefore the record is read back
		meta.businessId = voucherId;
		meta.diff = "created load/unload voucher " + std::to_string(voucherId)
			+ " of waybill " + std::to_string(waybillId);
		meta.extraData = buildExtraData(waybillId, type, voucherId);

		auto detail = WaybillService().queryLoadUnloadDetail(voucherId);
		if (!detail)
		{
			writeSyslog(payload, meta, false, "loading/unloading record not found after insert");
			jvo->init(nullptr, RS_SERVER_ERROR);
			return jvo;
		}

		writeSyslog(payload, meta, true, nullptr);
		jvo->success(detail);
	}
	catch (const std::exception& e)
	{
		writeSyslog(payload, meta, false, e.what());
		jvo->init(nullptr, RS_SERVER_ERROR);
		jvo->message = e.what();
	}
	catch (...)
	{
		writeSyslog(payload, meta, false, "unknown server error");
		jvo->init(nullptr, RS_SERVER_ERROR);
	}

	return jvo;
}

LoadUnloadEditJsonVO::Wrapper WaybillController::execModifyLoadUnload(const ModifyLoadUnloadDTO::Wrapper& dto,
	const PayloadDTO& payload,
	const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request)
{
	auto jvo = LoadUnloadEditJsonVO::createShared();

	LogMeta meta;
	meta.url = "/app/common/waybill/modify-load-unload";
	meta.method = "PUT";
	meta.content = "modify loading/unloading record";
	meta.operateType = OPERATE_TYPE_UPDATE;
	meta.operateTypeDesc = "update";
	fillCallerInfo(meta, request);

	OATPP_COMPONENT(std::shared_ptr<oatpp::data::mapping::ObjectMapper>, objMapper);
	meta.param = toJson(objMapper, dto);

	// The c8 contract marks waybillId, voucherId, attachment and operateTime as required
	if (!dto || !dto->waybillId || !dto->voucherId
		|| !dto->attachment || dto->attachment->empty()
		|| !dto->operateTime || dto->operateTime->empty()) {
		writeSyslog(payload, meta, false, "waybillId, voucherId, attachment and operateTime are required");
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = "waybillId, voucherId, attachment and operateTime are required";
		return jvo;
	}

	const int64_t voucherId = dto->voucherId.getValue(0);
	const int32_t type = dto->type ? dto->type.getValue(0) : 0;

	// Business document addressed by this request, used by the data tracer
	meta.businessId = voucherId;
	meta.diff = describeVoucherChange(dto);
	meta.extraData = buildExtraData(dto->waybillId.getValue(0), type, voucherId);

	const int64_t ret = WaybillService().modifyVoucher(dto);

	if (ret <= 0) {
		writeSyslog(payload, meta, false, resultText(ret));
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = resultText(ret);
		return jvo;
	}

	// Response must carry the stored values, therefore the record is read back
	auto detail = WaybillService().queryLoadUnloadDetail(voucherId);
	if (!detail) {
		writeSyslog(payload, meta, false, "loading/unloading record not found after update");
		jvo->init(nullptr, RS_SERVER_ERROR);
		return jvo;
	}

	writeSyslog(payload, meta, true, nullptr);
	jvo->success(detail);
	return jvo;
}

ModifyLeadSealJsonVO::Wrapper WaybillController::execModifyLeadSeal(const ModifyLeadSealDTO::Wrapper& dto,
	const PayloadDTO& payload,
	const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request)
{
	auto jvo = ModifyLeadSealJsonVO::createShared();

	LogMeta meta;
	meta.url = "/app/common/waybill/modify-lead-seal";
	meta.method = "PUT";
	meta.content = "modify lead seal number";
	meta.businessType = BUSINESS_TYPE_WAYBILL;
	meta.businessTypeDesc = "waybill";
	meta.operateType = OPERATE_TYPE_UPDATE;
	meta.operateTypeDesc = "update";
	fillCallerInfo(meta, request);

	OATPP_COMPONENT(std::shared_ptr<oatpp::data::mapping::ObjectMapper>, objMapper);
	meta.param = toJson(objMapper, dto);

	// The c8 contract marks waybillId and leadSealNumber as required
	if (!dto || !dto->waybillId || !dto->leadSealNumber || dto->leadSealNumber->empty()) {
		writeSyslog(payload, meta, false, "waybillId and leadSealNumber are required");
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = "waybillId and leadSealNumber are required";
		return jvo;
	}

	const int64_t waybillId = dto->waybillId.getValue(0);

	// Business document addressed by this request is the waybill itself
	meta.businessId = waybillId;
	meta.extraData = buildExtraData(waybillId, 0, 0);
	meta.diff = "leadSealNumber: "
		+ (dto->previousLeadSealNumber && !dto->previousLeadSealNumber->empty()
			? std::string(dto->previousLeadSealNumber->c_str())
			: std::string("(not provided)"))
		+ " -> " + std::string(dto->leadSealNumber->c_str());

	const int64_t ret = WaybillService().modifyLeadSeal(dto);

	if (ret <= 0) {
		writeSyslog(payload, meta, false, resultText(ret));
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = resultText(ret);
		return jvo;
	}

	auto vo = ModifyLeadSealVO::createShared();
	vo->waybillId = dto->waybillId;
	vo->leadSealNumber = dto->leadSealNumber;
	vo->updateTime = SimpleDateTimeFormat::format();
	jvo->success(vo);

	writeSyslog(payload, meta, true, nullptr);
	return jvo;
}

