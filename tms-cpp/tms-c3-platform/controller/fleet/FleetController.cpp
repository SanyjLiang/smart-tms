#include "stdafx.h"
#include "FleetController.h"
#include "../../service/fleet/FleetService.h"
#include "controller/ApiDeclarativeServicesHelper.h"

// Query driver list
DriverPageJsonVO::Wrapper FleetController::execQueryAllDrivers(const DriverQuery::Wrapper& query, const PayloadDTO& payload)
{
	// The enterprise id comes from the JWT payload, the request does not change.
	const int64_t enterpriseId = payload.getEnterpriseId();
	const uint64_t enterpriseKey = enterpriseId > 0 ? static_cast<uint64_t>(enterpriseId) : 0;

	auto result = FleetService().listdrivers(query, enterpriseKey);

	auto jvo = DriverPageJsonVO::createShared();
	jvo->success(result);

	// Write the syslog record through the declarative SyslogApiClient.
	try
	{
		API_CLIENT_CREATE(client, mapper, SyslogApiClient, "syslog");

		auto logBody = OperatorLogAddDTO::createShared();
		logBody->operateUserId = std::stoll(payload.getId());
		logBody->operateUserName = oatpp::String(payload.getUsername());
		logBody->enterpriseId = payload.getEnterpriseId();
		logBody->module = oatpp::String(ZH_WORDS_GETTER("fleet.log.module"));
		logBody->content = oatpp::String(ZH_WORDS_GETTER("fleet.log.query-drivers-content"));
		logBody->url = oatpp::String("/fleet/query-all-drivers");
		logBody->method = oatpp::String("GET");

		const uint64_t fleetId = query && query->fleetId ? query->fleetId.getValue(0) : 0;
		const uint64_t pageIndex = query ? query->pageIndex.getValue(0) : 0;
		const uint64_t pageSize = query ? query->pageSize.getValue(0) : 0;
		logBody->param = oatpp::String("{\"fleetId\":" + std::to_string(fleetId)
			+ ",\"pageIndex\":" + std::to_string(pageIndex)
			+ ",\"pageSize\":" + std::to_string(pageSize) + "}");

		logBody->successFlag = result ? 1 : 0;
		if (!result)
		{
			logBody->failReason = oatpp::String(ZH_WORDS_GETTER("fleet.log.query-drivers-fail"));
		}
		client->addOperatorLog(payload.getToken(), logBody);
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("FleetSyslog", "write syslog failed: %s", e.what());
	}
	return jvo;
}

// Add vehicle
StringJsonVO::Wrapper FleetController::execAddVehicle(const VehicleAddDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = StringJsonVO::createShared();
	std::string errmsg = dto->validate();
	if (errmsg != "")
	{
		jvo->init(errmsg, RS_PARAMS_INVALID);
		return jvo;
	}

	dto->setPayload(&payload);

	std::string id = FleetService().saveVehicleAddDate(dto);
	if (id != "") {
		jvo->success(id);
	}
	else
	{
		jvo->fail("");
	}

	// Write the syslog record through the declarative SyslogApiClient.
	try
	{
		API_CLIENT_CREATE(client, mapper, SyslogApiClient, "syslog");

		auto logBody = OperatorLogAddDTO::createShared();
		logBody->operateUserId = std::stoll(payload.getId());
		logBody->operateUserName = oatpp::String(payload.getUsername());
		logBody->enterpriseId = payload.getEnterpriseId();
		logBody->module = oatpp::String(ZH_WORDS_GETTER("fleet.log.module"));

		const uint64_t fleetId = dto->fleetId.getValue(0);
		const uint64_t vehicleId = dto->vehicleId.getValue(0);
		logBody->content = oatpp::String(ZH_WORDS_GETTER("fleet.log.add-vehicle-content")
			+ std::to_string(fleetId)
			+ ZH_WORDS_GETTER("fleet.log.add-vehicle-vehicle")
			+ std::to_string(vehicleId));
		logBody->url = oatpp::String("/fleet/add-vehicle");
		logBody->method = oatpp::String("POST");
		logBody->param = oatpp::String("{\"fleetId\":" + std::to_string(fleetId)
			+ ",\"vehicleId\":" + std::to_string(vehicleId)
			+ ",\"fleetItemId\":" + id + "}");

		logBody->successFlag = id.empty() ? 0 : 1;
		if (id.empty())
		{
			logBody->failReason = oatpp::String(ZH_WORDS_GETTER("fleet.log.add-vehicle-fail"));
		}
		client->addOperatorLog(payload.getToken(), logBody);
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("FleetSyslog", "write syslog failed: %s", e.what());
	}
	return jvo;
}

// Remove vehicle association
BooleanJsonVO::Wrapper FleetController::execRemoveVehicle(const UInt64& fleetItemId, const PayloadDTO& payload)
{
	auto jvo = BooleanJsonVO::createShared();
	const uint64_t id = fleetItemId.getValue(0);
	const int64_t enterpriseId = payload.getEnterpriseId();
	if (id == 0 || enterpriseId <= 0)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	const bool removed = FleetService().removeVehicle(id, static_cast<uint64_t>(enterpriseId));
	if (removed)
		jvo->success(true);
	else
		jvo->fail(false);

	// Write the syslog record through the declarative SyslogApiClient.
	try
	{
		API_CLIENT_CREATE(client, mapper, SyslogApiClient, "syslog");

		auto logBody = OperatorLogAddDTO::createShared();
		logBody->operateUserId = std::stoll(payload.getId());
		logBody->operateUserName = oatpp::String(payload.getUsername());
		logBody->enterpriseId = payload.getEnterpriseId();
		logBody->module = oatpp::String(ZH_WORDS_GETTER("fleet.log.module"));
		logBody->content = oatpp::String(ZH_WORDS_GETTER("fleet.log.remove-vehicle-content")
			+ std::to_string(id));
		logBody->url = oatpp::String("/fleet/remove-vehicle");
		logBody->method = oatpp::String("DELETE");
		logBody->param = oatpp::String("{\"fleetItemId\":" + std::to_string(id) + "}");
		logBody->successFlag = removed ? 1 : 0;
		if (!removed)
		{
			logBody->failReason = oatpp::String(ZH_WORDS_GETTER("fleet.log.remove-vehicle-fail"));
		}
		client->addOperatorLog(payload.getToken(), logBody);
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("FleetSyslog", "write syslog failed: %s", e.what());
	}
	return jvo;
}

// Delete fleet
StringJsonVO::Wrapper FleetController::execDeleteFleet(const FleetDeleteDTO::Wrapper& dto, const PayloadDTO& payload, const std::shared_ptr<IncomingRequest>& request)
{
	// Response object
	auto jvo = StringJsonVO::createShared();
	// Parameter validation
	std::string errmsg = dto->validate();
	if (errmsg != "")
	{
		jvo->init(errmsg, RS_PARAMS_INVALID);
		return jvo;
	}

	// Execute the soft delete
	dto->setPayload(&payload);
	auto id = oatpp::utils::conversion::uint64ToStr(dto->fleetId);
	auto ok = FleetService().deleteFleet(dto);

	// write the syslog records
	try
	{
		API_CLIENT_CREATE(client, mapper, SyslogApiClient, "syslog");
		
		// 1. operation log
		auto logBody = OperatorLogAddDTO::createShared();
		// assemble object
		logBody->operateUserId = std::stoll(payload.getId());
		logBody->operateUserName = oatpp::String(payload.getUsername());
		logBody->enterpriseId = payload.getEnterpriseId();
		logBody->module = oatpp::String(ZH_WORDS_GETTER("fleet.log.module"));
		logBody->content = oatpp::String(ZH_WORDS_GETTER("fleet.log.delete-content") + id);
		logBody->url = oatpp::String("/fleet/delete-fleet");
		logBody->method = oatpp::String("DELETE");
		logBody->param = oatpp::String("{\"fleetId\":" + id + "}");
		logBody->successFlag = ok ? 1 : 0;
		logBody->ip = request->getHeader("X-Real-IP");
		logBody->userAgent = request->getHeader("User-Agent");
		if (!ok)
		{
			logBody->failReason = oatpp::String(ZH_WORDS_GETTER("fleet.log.delete-fail"));
		}
		client->addOperatorLog(payload.getToken(), logBody);
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("FleetSyslog", "write syslog failed: %s", e.what());
	}
	if (ok)
		jvo->success(id);
	else
		jvo->fail(nullptr);
	return jvo;
}

// Audit fleet
StringJsonVO::Wrapper FleetController::execUpdateFleetAudit(const FleetAuditDTO::Wrapper& dto, const PayloadDTO& payload, const std::shared_ptr<IncomingRequest>& request)
{
	// Response object
	auto jvo = StringJsonVO::createShared();
	// Parameter validation
	std::string errmsg = dto->validate();
	if (errmsg != "")
	{
		jvo->init(errmsg, RS_PARAMS_INVALID);
		return jvo;
	}
	// Set payload object
	dto->setPayload(&payload);
	// Execute audit
	auto id = oatpp::utils::conversion::uint64ToStr(dto->fleetId);
	auto ok = FleetService().auditFleet(dto);
	// write the syslog records
	try
	{
		API_CLIENT_CREATE(client, mapper, SyslogApiClient, "syslog");

		// Build the readable content: audit result plus the optional remark
		const int32_t auditStatus = dto->auditStatus.getValue(0);   // 2 approved, 3 rejected
		const std::string result = (auditStatus == 2)
			? ZH_WORDS_GETTER("fleet.log.audit-approved")
			: ZH_WORDS_GETTER("fleet.log.audit-rejected");
		const std::string remark = dto->auditRemark.getValue("");
		std::string content = ZH_WORDS_GETTER("fleet.log.audit-content") + id
			+ ZH_WORDS_GETTER("fleet.log.audit-result") + result;
		if (!remark.empty())
		{
			content += ZH_WORDS_GETTER("fleet.log.audit-remark") + remark;
		}

		// 1. operation log
		auto logBody = OperatorLogAddDTO::createShared();
		// assemble object
		logBody->operateUserId = std::stoll(payload.getId());
		logBody->operateUserName = oatpp::String(payload.getUsername());
		logBody->enterpriseId = payload.getEnterpriseId();
		logBody->module = oatpp::String(ZH_WORDS_GETTER("fleet.log.module"));
		logBody->content = oatpp::String(content);
		logBody->url = oatpp::String("/fleet/update-fleet-audit");
		logBody->method = oatpp::String("PUT");
		logBody->param = oatpp::String("{\"fleetId\":" + id + ",\"auditStatus\":" + std::to_string(auditStatus) + "}");
		logBody->successFlag = ok ? 1 : 0;
		logBody->ip = request->getHeader("X-Real-IP");
		logBody->userAgent = request->getHeader("User-Agent");
		if (!ok)
		{
			logBody->failReason = oatpp::String(ZH_WORDS_GETTER("fleet.log.audit-fail"));
		}
		client->addOperatorLog(payload.getToken(), logBody);
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("FleetSyslog", "write syslog failed: %s", e.what());
	}
	if (ok)
		jvo->success(id);
	else
		jvo->fail(nullptr);
	return jvo;
}

// List all vehicles of the fleet
FleetVehicleJsonVO::Wrapper FleetController::execListAllVehicle(const UInt64& fleetId, const PayloadDTO& payload)
{
	// Response object
	auto jvo = FleetVehicleJsonVO::createShared();
	// Execute the list all vehicle
	auto res = FleetService().listAllFleetVehicle(fleetId, payload.getEnterpriseId());
	if (res) 
	{
		jvo->success(res);
	}
	else
	{
		jvo->fail(res);
	}
	return jvo;
}

// Query all fleets
FleetPageJsonVO::Wrapper FleetController::execQueryAllFleet(const FleetQuery::Wrapper& query)
{
	// 查询数据
	auto result = FleetService().listAll(query);
	// 响应结果
	auto jvo = FleetPageJsonVO::createShared();
	jvo->success(result);
	return jvo;
}

// Query fleet detail
FleetJsonVO::Wrapper FleetController::execQueryOneFleet(const Int64& fleetId)
{
	auto jvo = FleetJsonVO::createShared();

	// The fleet id is required and must be positive
	if (!fleetId || fleetId.getValue(0) <= 0)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	// Query the fleet base info and its bank cards
	auto res = FleetService().getById(fleetId.getValue(0));
	if (!res)
	{
		jvo->fail(nullptr);
		return jvo;
	}

	jvo->success(res);
	return jvo;
}

// Add fleet
Uint64JsonVO::Wrapper FleetController::execAddFleet(const FleetAddDTO::Wrapper& dto, const PayloadDTO& payload)
{
	// 定义返回数据对象
	auto jvo = Uint64JsonVO::createShared();

	// 参数校验
	std::string errmsg = dto->validate();
	if (errmsg != "")
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	//将认证信息放入DTO，供Service读取当前用户和企业信息
	dto->setPayload(&payload);

	// 调用service保存车队信息，返回车队ID
	std::string FleetId = FleetService().saveData(dto);

	//调用系统日志服务，记录本次新增操作
	try
	{
		// 使用项目已有的宏创建系统日志客户端
		API_CLIENT_CREATE(syslogClient, objectMapper, SyslogApiClient, "syslog");

		// 组装操作日志
		auto operationLog = OperatorLogAddDTO::createShared();
		// 操作人和企业信息来自当前登录用户
		operationLog->operateUserId = std::stoll(payload.getId());
		operationLog->operateUserName = payload.getUsername();
		operationLog->enterpriseId = payload.getEnterpriseId();

		// 记录操作模块、内容和请求信息
		operationLog->module = u8"车队管理";
		operationLog->content = u8"新增车队";
		operationLog->url = "/fleet/add-fleet";
		operationLog->method = "POST";

		// 1 表示成功，0 表示失败
		operationLog->successFlag = FleetId.empty() ? 0 : 1;
		if (FleetId.empty())
		{
			operationLog->failReason = u8"新增车队失败";
		}

		// 调用 Java 系统日志的 POST 接口
		auto response = syslogClient->addOperatorLog(
			payload.getToken(), operationLog); // 把这个DTO 的内容直接写进去

		if (!response)
		{
			std::cerr << "日志服务没有响应" << std::endl;
		}
		else
		{
			// 无论 HTTP 成功还是失败，都打印状态码和响应内容
			std::cout << "日志服务 HTTP 状态码："
				<< response->getStatusCode() << std::endl;

			auto body = response->readBodyToString();
			std::cout << "日志服务响应内容："
				<< (body ? body->c_str() : "空响应") << std::endl;
		}
		//// 检查 HTTP 请求是否成功
		//if (!response)
		//{
		//	std::cerr << "车队新增结果已返回，但日志服务没有响应" << std::endl;
		//}
		//else if (response->getStatusCode() != 200)
		//{
		//	std::cerr << "车队新增结果已返回，但操作日志请求失败，HTTP 状态码："
		//		<< response->getStatusCode() << std::endl;

		//	std::cerr << "日志服务返回内容："
		//		<< response->readBodyToString()->c_str() << std::endl;
		//}
	}

	catch (const std::exception& e)
	{
		// 记录日志服务的异常，保留车队新增接口本身的执行结果
		std::cerr << "新增车队操作日志异常: " << e.what() << std::endl;
	}
	if (FleetId != "") {
		jvo->success(oatpp::UInt64(std::stoull(FleetId)));
	}
	else
	{
		jvo->fail(nullptr);
	}
	//响应结果
	return jvo;
}

// Modify fleet
StringJsonVO::Wrapper FleetController::execModifyFleet(const FleetDTO::Wrapper& dto, const PayloadDTO& payload)
{
	// 定义返回数据对象
	auto jvo = StringJsonVO::createShared();
	// 参数校验
	if (!dto->validate().empty())
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	// 执行数据修改
	dto->setPayload(&payload);

	// 将车队 ID 转成当前返回对象需要的字符串
	const std::string id = dto->fleetId.getValue("");

	//执行车队修改
	bool update = FleetService().updateData(dto);
	if (update) {
		// 修改成功后，记录 DataTracer 业务操作日志
		try
		{
			// 创建系统日志客户端
			API_CLIENT_CREATE(syslogClient, objectMapper, SyslogApiClient, "syslog");

			// 创建单据操作日志对象
			auto tracer = DataTracerDTO::createShared();
			// 被修改的车队 ID
			tracer->businessId = std::stoll(dto->fleetId.getValue(""));
			// 日志模块约定的车队业务类型编码
			tracer->businessType = 4;
			// 车队类型对应的名称
			tracer->businessTypeDesc = u8"车队";

			// 操作类型 2 表示更新
			tracer->operateType = 2;
			tracer->operateTypeDesc = u8"更新";
			tracer->operateContent = u8"更新车队"; 

			// 从当前登录信息中获取操作人
			tracer->operatorId = std::stoll(payload.getId());
			tracer->operatorName = payload.getUsername();
			tracer->operatorType = payload.getUserType();
			tracer->operatorTypeDesc = payload.getUserTypeDesc();

			// 调用 DataTracer 的 POST 接口
			auto response = syslogClient->saveOperateRecord(
				payload.getToken(), tracer);

			if (!response)
			{
				std::cerr << "DataTracer service returned no response"
					<< std::endl;
			}
			else
			{
				// 输出 HTTP 状态码和响应体
				std::cout << "DataTracer HTTP status: "
					<< response->getStatusCode() << std::endl;

				auto body = response->readBodyToString();

				std::cout << "DataTracer response: "
					<< (body ? body->c_str() : "empty response")
					<< std::endl;
			}
		}
		catch (const std::exception& e)
		{
			// 日志服务异常时，输出原因，车队接口仍返回实际修改结果
			std::cerr << "DataTracer request error: "
				<< e.what() << std::endl;
		}
		jvo->success(id);
	}
	else
	{
		jvo->fail(id);
	}
	// 响应结果
	return jvo;
}
