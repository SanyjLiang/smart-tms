/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/20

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
#include "VehicleController.h"
#include "controller/PlatformRequest.h"
#include "oatpp/core/parser/ParsingError.hpp"
#include "oatpp/parser/json/mapping/ObjectMapper.hpp"
#include "service/vehicle/VehicleAddService.h"
#include "service/vehicle/VehicleService.h"
#include "service/systemlog/SystemLogService.h"
#include "DbInit.h"

#include <algorithm>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace {

using oatpp::parser::json::mapping::Deserializer;
using oatpp::parser::json::mapping::ObjectMapper;

constexpr std::size_t MAX_VEHICLE_AUDIT_REMARK_BYTES = 65535;

template<class Integer>
oatpp::Void deserializeInteger(Deserializer*, oatpp::parser::Caret& caret, const Deserializer::Type* type)
{
    if (caret.isAtText("null", true))
    {
        return oatpp::Void(type);
    }

    typename Integer::UnderlyingType value = 0;
    const auto* begin = caret.getCurrData();
    const auto* end = caret.getData() + caret.getDataSize();
    const auto result = std::from_chars(begin, end, value);
    if (result.ec != std::errc{})
    {
        caret.setError("Invalid or out-of-range integer");
        return oatpp::Void(type);
    }
    caret.inc(result.ptr - begin);
    return Integer(value);
}

template<class Wrapper>
Wrapper parseVehicleBody(const oatpp::String& body)
{
    if (!body || body->empty())
    {
        return nullptr;
    }

    // 默认解析器会截断溢出的整数。新增和修改车辆共用带范围检查的解析器。
    static const auto mapper = [] {
        auto jsonMapper = ObjectMapper::createShared();
        auto deserializer = jsonMapper->getDeserializer();
        deserializer->setDeserializerMethod(oatpp::Int32::Class::CLASS_ID, deserializeInteger<oatpp::Int32>);
        deserializer->setDeserializerMethod(oatpp::UInt32::Class::CLASS_ID, deserializeInteger<oatpp::UInt32>);
        deserializer->setDeserializerMethod(oatpp::Int64::Class::CLASS_ID, deserializeInteger<oatpp::Int64>);
        return jsonMapper;
    }();

    oatpp::parser::Caret caret(body);
    auto dto = mapper->template readFromCaret<Wrapper>(caret);
    caret.skipBlankChars();
    if (caret.hasError() || caret.getPosition() != caret.getDataSize())
    {
        return nullptr;
    }
    return dto;
}

bool normalizeVehicleIds(const picojson::value& input, std::vector<std::int64_t>& ids)
{
    if (!input.is<picojson::array>() || input.get<picojson::array>().empty())
        return false;
    const auto& list = input.get<picojson::array>();
    ids.reserve(list.size());
    for (const auto& id : list)
    {
        if (!id.is<std::int64_t>() || id.get<std::int64_t>() <= 0)
            return false;
        ids.push_back(id.get<std::int64_t>());
    }
    std::sort(ids.begin(), ids.end());
    ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
    return true;
}

} // namespace

std::shared_ptr<VehicleController::OutgoingResponse> VehicleController::handleAddVehicle(
    const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload)
{
    // 先读完请求体，再校验用户角色，避免返回拒绝响应时连接被重置。
    const auto rawBody = request->readBodyToString();
    VehicleAddDTO::Wrapper dto;
    try
    {
        dto = parseVehicleBody<VehicleAddDTO::Wrapper>(rawBody);
    }
    // JSON 语法错误或字段类型不匹配时，向调用方返回参数错误。
    catch (const oatpp::parser::ParsingError&)
    {
        return handleError(Status::CODE_400, ZH_WORDS_GETTER("vehicle.error.body"));
    }
    if (!dto)
    {
        return handleError(Status::CODE_400, ZH_WORDS_GETTER("vehicle.error.body"));
    }
    std::int64_t operatorId = 0;
    if (!vehicleManagementRequest::hasEnterpriseAccess(payload) ||
        !vehicleManagementRequest::parseUnsignedDecimal(oatpp::String(payload.getId()), operatorId) ||
        operatorId <= 0)
    {
        return handleError(Status::CODE_403, ZH_WORDS_GETTER("vehicle.error.user-type"));
    }

    if (const auto error = dto->validate())
    {
        return handleError(Status::CODE_400, error);
    }
    std::int64_t vehicleId = 0;
    std::string failReason;
    bool succeeded = false;
    std::shared_ptr<OutgoingResponse> errorResponse;
    try
    {
        vehicleId = VehicleAddService().addVehicle(*dto.get(), payload, operatorId);
        succeeded = true;
    }
    catch (const std::invalid_argument&)
    {
        failReason = ZH_WORDS_GETTER("vehicle.error.references");
        errorResponse = handleError(Status::CODE_400, failReason);
    }
    catch (const std::exception& error)
    {
        OATPP_LOGE("VehicleController", "%s", error.what());
        failReason = error.what();
        errorResponse = handleError(Status::CODE_500, ZH_WORDS_GETTER("vehicle.error.add-failed"));
    }
    // 向系统日志服务上报操作日志和单据日志
    SystemLogService().addOperateLog(payload, u8"车辆", u8"新增车辆",
        "/vehicle/add-vehicle", "POST", rawBody ? *rawBody : std::string(), succeeded, failReason);
    if (succeeded)
    {
        SystemLogService().addDataTracerLog(payload, 2, static_cast<uint64_t>(vehicleId), 1, u8"新增车辆");
        API_HANDLER_RESP_VO(createAddVehicleSuccess());
    }
    return errorResponse;
}

std::shared_ptr<VehicleController::OutgoingResponse> VehicleController::handleModifyVehicle(
    const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload)
{
    const auto rawBody = request->readBodyToString();
    VehicleModifyDTO::Wrapper dto;
    try
    {
        dto = parseVehicleBody<VehicleModifyDTO::Wrapper>(rawBody);
    }
    catch (const oatpp::parser::ParsingError&)
    {
        return handleError(Status::CODE_400, ZH_WORDS_GETTER("vehicle.error.body"));
    }
    if (!dto)
    {
        return handleError(Status::CODE_400, ZH_WORDS_GETTER("vehicle.error.body"));
    }
    if (payload.getUserType() != EMPLOYEE_USER_TYPE)
    {
        return handleError(Status::CODE_403, ZH_WORDS_GETTER("vehicle.modify.error.user-type"));
    }
    if (const auto error = dto->validate())
    {
        return handleError(Status::CODE_400, error);
    }
    if (dto->shorthand)
    {
        if (const auto error = VehicleAddDTO::validateShorthand(dto->shorthand))
        {
            return handleError(Status::CODE_400, error);
        }
    }
    if (const auto error = VehicleAddDTO::validateRemark(dto->remark))
    {
        return handleError(Status::CODE_400, error);
    }

    if (!DbInit::getConnPool())
    {
        return handleError(Status::CODE_503, RS_SERVER_ERROR.getMessage());
    }
    const auto result = VehicleService().modifyVehicle(dto, payload);
    // 向系统日志服务上报操作日志和单据日志
    SystemLogService().addOperateLog(payload, u8"车辆", u8"修改车辆",
        "/vehicle/modify-vehicle", "PUT", rawBody ? *rawBody : std::string(),
        result.success, result.success ? std::string() : result.error.message);
    if (!result.success)
    {
        auto response = StringJsonVO::createShared();
        response->setStatus(ResultStatus(result.error.message, static_cast<int32_t>(result.error.code)));
        API_HANDLER_RESP_VO(response);
    }
    if (dto->vehicleId && dto->vehicleId > 0)
    {
        SystemLogService().addDataTracerLog(payload, 2,
            static_cast<uint64_t>(dto->vehicleId.getValue(0)), 2, u8"修改车辆");
    }
    API_HANDLER_RESP_VO(createModifyVehicleResponse());
}

StringJsonVO::Wrapper VehicleController::createModifyVehicleResponse()
{
    auto response = StringJsonVO::createShared();
    response->success(ZH_WORDS_GETTER("vehicle.modify.success"));
    return response;
}

VehicleAddDTO::Wrapper VehicleController::createAddVehicleExample()
{
    auto dto = VehicleAddDTO::createShared();
    dto->vehicleNumber = ZH_WORDS_GETTER("vehicle.example.vehicle-number");
    dto->shorthand = "A12345";
    dto->businessMode = 1;
    dto->vehiclePlateColorCode = 2;
    dto->vehicleType = "Q11";
    dto->bracketId = 3001;
    dto->driverIdList->push_back(4001);
    dto->registerDate = "2026-03-28";

    // 请求示例随车提交已上传的行驶证附件对象。
    auto document = VehicleFileReferenceDTO::createShared();
    document->fileKey = "vehicle/licence-front.pdf";
    document->fileId = 2002;
    document->fileName = "licence-front.pdf";
    document->fileUrl = "https://example.com/files/licence-front.pdf";
    document->fileSize = 20480;
    document->fileType = "pdf";
    dto->drivingLicenseAttachment->push_back(document);
    return dto;
}

NoDataJsonVO::Wrapper VehicleController::createAddVehicleSuccess()
{
    auto result = NoDataJsonVO::createShared();
    result->init(RS_SUCCESS);
    return result;
}

std::shared_ptr<VehicleController::OutgoingResponse> VehicleController::execRemoveVehicle(
    const std::shared_ptr<IncomingRequest>& request)
{
    using namespace vehicleManagementRequest;
    const auto body = request->readBodyToString();
    const auto auth = authorizeWrite(*this, *request);
    const auto& payload = auth->getPayload();
    const auto json = readJsonObject(body);
    if (!json.is<picojson::object>())
        return errorResponse(*this, Status::CODE_400, "vehicle.error.body");
    if (!hasOperator(payload))
        return errorResponse(*this, Status::CODE_403, "vehicle.management.forbidden");
    std::vector<std::int64_t> ids;
    if (!normalizeVehicleIds(json.get("vehicleIdList"), ids))
        return errorResponse(*this, Status::CODE_400, "vehicle.management.ids");
    bool succeeded = false;
    auto response = execute(*this, [&] {
        VehicleManagementService().removeVehicles(ids, payload);
        succeeded = true;
        return VehicleOperationVO::createShared();
    });
    // 向系统日志服务上报操作日志，成功时按车辆 ID 逐条记录单据日志
    SystemLogService().addOperateLog(payload, u8"车辆", u8"删除车辆",
        "/vehicle/remove-vehicle", "DELETE", body ? *body : std::string(),
        succeeded, succeeded ? std::string() : std::string(u8"操作失败"));
    if (succeeded)
    {
        for (const auto id : ids)
        {
            SystemLogService().addDataTracerLog(payload, 2, static_cast<uint64_t>(id), 3, u8"删除车辆");
        }
    }
    return response;
}

std::shared_ptr<VehicleController::OutgoingResponse> VehicleController::execAuditVehicle(
    const std::shared_ptr<IncomingRequest>& request)
{
    using namespace vehicleManagementRequest;
    const auto body = request->readBodyToString();
    const auto auth = authorizeWrite(*this, *request);
    const auto& payload = auth->getPayload();
    const auto json = readJsonObject(body);
    if (!json.is<picojson::object>())
        return errorResponse(*this, Status::CODE_400, "vehicle.error.body");
    if (!hasOperator(payload))
        return errorResponse(*this, Status::CODE_403, "vehicle.management.forbidden");
    std::vector<std::int64_t> ids;
    if (!normalizeVehicleIds(json.get("vehicleIdList"), ids))
        return errorResponse(*this, Status::CODE_400, "vehicle.management.ids");
    const auto status = readAuditStatus(json);
    if (status == 0)
        return errorResponse(*this, Status::CODE_400, "vehicle.management.audit-status");
    const auto& field = json.get("auditRemark");
    if (!field.is<picojson::null>() && !field.is<std::string>())
        return errorResponse(*this, Status::CODE_400, "vehicle.error.body");
    const auto remark = field.is<std::string>() ? field.get<std::string>() : std::string{};
    if (remark.size() > MAX_VEHICLE_AUDIT_REMARK_BYTES)
        return errorResponse(*this, Status::CODE_400, "vehicle.management.audit-remark");
    bool succeeded = false;
    auto response = execute(*this, [&] {
        VehicleManagementService().auditVehicles(ids, status, remark, payload);
        succeeded = true;
        return VehicleOperationVO::createShared();
    });
    // 向系统日志服务上报操作日志，成功时按车辆 ID 逐条记录单据日志
    SystemLogService().addOperateLog(payload, u8"车辆", u8"审核车辆",
        "/vehicle/modify-audit", "PUT", body ? *body : std::string(),
        succeeded, succeeded ? std::string() : std::string(u8"操作失败"));
    if (succeeded)
    {
        for (const auto id : ids)
        {
            SystemLogService().addDataTracerLog(payload, 2, static_cast<uint64_t>(id), 4, u8"审核车辆");
        }
    }
    return response;
}

VehiclePageJsonVO::Wrapper VehicleController::executeQueryAll(
    const VehicleQuery::Wrapper& query ,
    const PayloadDTO& payload)
{
    auto result = VehiclePageJsonVO::createShared();

    if(!query)
    {
        result->setStatus(ResultStatus(ZH_WORDS_GETTER("driver.error.query") , 9995));
        return result;
    }

    auto error = query->validate();
    if(!error.empty())
    {
        result->setStatus(ResultStatus(error , 9995));
        return result;
    }

    auto page = VehicleService().queryAll(query , payload.getEnterpriseId());
    result->success(page);
    return result;
}

VehicleDetailVO::Wrapper VehicleController::createVehicleDetailExample()
{
	auto vehicle = VehicleDetailDTO::createShared();
	vehicle->vehicleId = 2001;
	vehicle->vehicleNumber = ZH_WORDS_GETTER("vehicle.example.vehicle-number");
	vehicle->shorthand = "A12345";
	vehicle->businessMode = 1;
	vehicle->vehiclePlateColorCode = 2;
	vehicle->vehicleType = "Q11";
	vehicle->bracketId = 3001;
	vehicle->bracketNo = ZH_WORDS_GETTER("vehicle.example.bracket-no");
	vehicle->grossMass = 18000.0;
	vehicle->vehicleTonnage = 12000.0;
	vehicle->curbWeight = 6000.0;
	vehicle->tractionWeight = 40000.0;
	vehicle->ownerType = 1;
	vehicle->vin = "LSVAM4187C2184847";
	vehicle->model = "HOWO T7H";
	vehicle->nature = u8"货运";
	vehicle->engineNumber = "8765023";
	vehicle->vehicleEnergyType = u8"柴油";
	vehicle->auditStatus = 1;
	vehicle->disabledFlag = false;
	vehicle->enterpriseName = ZH_WORDS_GETTER("vehicle.example.enterprise-name");
	vehicle->managerName = ZH_WORDS_GETTER("vehicle.example.manager-name");
	vehicle->createUserName = ZH_WORDS_GETTER("vehicle.example.create-user-name");
	vehicle->createTime = "2026-11-24 10:00:00";
	vehicle->remark = ZH_WORDS_GETTER("vehicle.example.remark");

	auto result = VehicleDetailVO::createShared();
	result->success(vehicle);
	return result;
}

std::shared_ptr<VehicleController::OutgoingResponse> VehicleController::execQueryById(
    const oatpp::String& vehicleId, const PayloadDTO& actor)
{
    if (!platformrequest::isEmployee(actor))
        return handleError(Status::CODE_403, ZH_WORDS_GETTER("platform.employee"));
    int64_t id;
    if (!vehicleId || !platformrequest::parseNumber(*vehicleId, id))
        return handleError(Status::CODE_400, ZH_WORDS_GETTER("platform.invalid-id"));

    VehicleDetailDTO::Wrapper data;
    try {
        data = VehicleService().getById(id, actor);
    } catch (const ServiceException& error) {
        return handleError(platformrequest::errorStatus(error.getCode()), error.what());
    } catch (const std::exception&) {
        return handleError(Status::CODE_500, ZH_WORDS_GETTER("platform.database-error"));
    }
    auto result = VehicleDetailVO::createShared();
    result->success(data);
    return createDtoResponse(Status::CODE_200, result);
}
