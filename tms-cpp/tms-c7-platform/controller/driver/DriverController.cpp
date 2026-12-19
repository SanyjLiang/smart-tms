/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/24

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
#include "DriverController.h"
#include "oatpp/core/parser/ParsingError.hpp"
#include "oatpp/core/parser/Caret.hpp"

#include "controller/PlatformRequest.h"
#include "service/driver/DriverService.h"
#include "service/systemlog/SystemLogService.h"

namespace {

// Shared values for the driver Swagger examples.
template <typename Driver>
void fillDriverBaseExample(Driver& driver)
{
	driver.driverName = ZH_WORDS_GETTER("driver.example.driver-name");
	driver.telephone = "13800000000";
	driver.drivingLicense = "110101199001011234";
	driver.shorthandCode = "A1001";
	driver.businessMode = 1;
	driver.vehicleClass = 1;
}

} // anonymous namespace

DriverPageVO::Wrapper DriverController::createDriverListExample()
{
	auto page = DriverPageDTO::createShared();
	page->pageIndex = 1;
	page->pageSize = 10;
	page->total = 1;
	page->pages = 1;
	page->rows = oatpp::List<DriverListDTO::Wrapper>::createShared();

	auto driver = DriverListDTO::createShared();
	driver->driverId = 1001;
	fillDriverBaseExample(*driver.get());
	driver->auditStatus = 1;
	driver->status = 1;
	driver->enterpriseName = ZH_WORDS_GETTER("driver.example.enterprise-name");
	driver->managerName = ZH_WORDS_GETTER("driver.example.manager-name");
	driver->createUserName = ZH_WORDS_GETTER("driver.example.create-user-name");
	driver->createTime = "2026-11-24 10:00:00";
	page->rows->push_back(driver);

	auto result = DriverPageVO::createShared();
	result->success(page);
	return result;
}

DriverDetailVO::Wrapper DriverController::createDriverDetailExample()
{
	auto driver = DriverDetailDTO::createShared();
	driver->driverId = 1001;
	fillDriverBaseExample(*driver.get());
	driver->auditStatus = 1;
	driver->status = 1;
	driver->enterpriseName = ZH_WORDS_GETTER("driver.example.enterprise-name");
	driver->managerName = ZH_WORDS_GETTER("driver.example.manager-name");
	driver->createUserName = ZH_WORDS_GETTER("driver.example.create-user-name");
	driver->createTime = "2026-11-24 10:00:00";

	// Detail supplements the list fields with bank list and tax register sub objects.
	auto bank = DriverBankDTO::createShared();
	bank->bankId = 3001;
	bank->bankType = "ICBC";
	bank->bankBranchName = "ICBC Beijing Branch";
	bank->accountName = ZH_WORDS_GETTER("driver.example.driver-name");
	bank->bankAccount = "6222020200112233445";
	bank->taxpayerFlag = true;
	bank->defaultFlag = true;
	driver->bankList = oatpp::List<DriverBankDTO::Wrapper>::createShared();
	driver->bankList->push_back(bank);

	auto tax = DriverTaxRegisterDTO::createShared();
	tax->name = ZH_WORDS_GETTER("driver.example.driver-name");
	tax->idCard = "110101199001011234";
	tax->phone = "13800000000";
	tax->address = "Beijing Chaoyang District";
	driver->taxRegister = tax;

	auto result = DriverDetailVO::createShared();
	result->success(driver);
	return result;
}

std::shared_ptr<DriverController::OutgoingResponse> DriverController::execQueryAll(
    const QueryParams& params, const PayloadDTO& actor)
{
    if (!platformrequest::isEmployee(actor))
        return handleError(Status::CODE_403, ZH_WORDS_GETTER("platform.employee"));
    auto q = DriverQuery::createShared();
    const auto& fields = DriverQuery::Wrapper::getPropertiesMap();
    for (const auto& param : params.getAll()) {
        auto key = param.first.toString();
        if (fields.find(*key) == fields.end()) continue;
        const auto type = fields.at(*key)->type;
        auto raw = param.second.toString();
        if (type == oatpp::String::Class::getType()) {
            q[*key] = oatpp::String(URIUtil::urlDecode(*raw));
        } else if (type == oatpp::Boolean::Class::getType()) {
            if (*raw != "false" && *raw != "0") return handleError(Status::CODE_400, ZH_WORDS_GETTER("platform.active-only"));
            q[*key] = oatpp::Boolean(false);
        } else {
            int64_t number;
            if (!platformrequest::parseNumber(*raw, number) || (type == oatpp::Int32::Class::getType() && number > INT32_MAX))
                return handleError(Status::CODE_400, ZH_WORDS_GETTER("platform.invalid-query"));
            if (type == oatpp::UInt64::Class::getType()) q[*key] = oatpp::UInt64(number);
            else q[*key] = oatpp::Int32(static_cast<int32_t>(number));
        }
    }

    DriverPageDTO::Wrapper page;
    try {
        page = DriverService().listAll(q, actor);
    } catch (const ServiceException& error) {
        return handleError(platformrequest::errorStatus(error.getCode()), error.what());
    } catch (const std::exception&) {
        return handleError(Status::CODE_500, ZH_WORDS_GETTER("platform.database-error"));
    }
    auto result = DriverPageVO::createShared();
    result->success(page);
    return createDtoResponse(Status::CODE_200, result);
}

std::shared_ptr<DriverController::OutgoingResponse> DriverController::execQueryById(
    const oatpp::String& driverId, const PayloadDTO& actor)
{
    if (!platformrequest::isEmployee(actor))
        return handleError(Status::CODE_403, ZH_WORDS_GETTER("platform.employee"));
    int64_t id;
    if (!driverId || !platformrequest::parseNumber(*driverId, id))
        return handleError(Status::CODE_400, ZH_WORDS_GETTER("platform.invalid-id"));

    DriverDetailDTO::Wrapper data;
    try {
        data = DriverService().getById(id, actor);
    } catch (const ServiceException& error) {
        return handleError(platformrequest::errorStatus(error.getCode()), error.what());
    } catch (const std::exception&) {
        return handleError(Status::CODE_500, ZH_WORDS_GETTER("platform.database-error"));
    }
    auto result = DriverDetailVO::createShared();
    result->success(data);
    return createDtoResponse(Status::CODE_200, result);
}

std::shared_ptr<DriverController::OutgoingResponse> DriverController::handleAddDriver(
    const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& actor)
{
    const auto body = request->readBodyToString();
    DriverAddDTO::Wrapper dto;
    try {
        // Use a caret so a JSON null never constructs ParsingError with a null message.
        oatpp::parser::Caret caret(body);
        dto = getDefaultObjectMapper()->readFromCaret<DriverAddDTO::Wrapper>(caret);
        caret.skipBlankChars();
        if (!dto || caret.hasError() || caret.canContinue())
            return handleError(Status::CODE_400, ZH_WORDS_GETTER("driver.error.body"));
    } catch (const oatpp::parser::ParsingError&) {
        return handleError(Status::CODE_400, ZH_WORDS_GETTER("driver.error.body"));
    }

    int64_t driverId = 0;
    std::string failReason;
    bool succeeded = false;
    std::shared_ptr<OutgoingResponse> errorResponse;
    try {
        driverId = DriverService().addDriver(dto, actor);
        succeeded = true;
    } catch (const ServiceException& error) {
        failReason = error.what();
        errorResponse = handleError(platformrequest::errorStatus(error.getCode()), error.what());
    } catch (const std::exception& error) {
        failReason = error.what();
        errorResponse = handleError(Status::CODE_500, ZH_WORDS_GETTER("platform.database-error"));
    }
    // 向系统日志服务上报操作日志和单据日志
    SystemLogService().addOperateLog(actor, u8"司机", u8"新增司机",
        "/driver/add-driver", "POST", body ? *body : std::string(), succeeded, failReason);
    if (succeeded) {
        if (driverId > 0) {
            SystemLogService().addDataTracerLog(actor, 3, static_cast<uint64_t>(driverId), 1, u8"新增司机");
        }
        return createDtoResponse(Status::CODE_200, createAddDriverSuccessResponse());
    }
    return errorResponse;
}

DriverAddDTO::Wrapper DriverController::createAddDriverExample()
{
	auto dto = DriverAddDTO::createShared();
	dto->driverName = ZH_WORDS_GETTER("driver.example.driver-name");
	dto->telephone = "13800000000";
	dto->drivingLicense = "110101199001011234";
	dto->shorthandCode = "A1001";
	dto->businessMode = 1;
	dto->vehicleClass = 1;
	dto->vehicleIdList = oatpp::List<oatpp::Int64>::createShared();
	dto->vehicleIdList->push_back(4001);
	return dto;
}

NoDataJsonVO::Wrapper DriverController::createAddDriverSuccessResponse()
{
	// Return the success example consistent with the Swagger doc for frontend integration.
	auto result = NoDataJsonVO::createShared();
	result->init(RS_SUCCESS);
	return result;
}

Int64JsonVO::Wrapper DriverController::executeModify(const DriverDTO::Wrapper& dto ,
	const PayloadDTO& payload)
{
	auto result = Int64JsonVO::createShared();

	if(!dto)
	{
		result->setStatus(ResultStatus(ZH_WORDS_GETTER("driver.error.body") , 9995));
		return result;
	}

	auto error = dto->validate();
	if(!error.empty())
	{
		result->setStatus(ResultStatus(error , 9995));
		return result;
	}

	const auto serialized = getDefaultObjectMapper()->writeToString(dto);
	const std::string param = serialized ? *serialized : std::string();
	const auto serviceError = DriverService().modifyDriver(dto , payload);
	const bool succeeded = serviceError.empty();
	// 向系统日志服务上报操作日志和单据日志
	SystemLogService().addOperateLog(payload, u8"司机", u8"修改司机",
		"/driver", "PUT", param, succeeded, serviceError);
	if(!succeeded)
	{
		result->setStatus(ResultStatus(serviceError , 9995));
		return result;
	}

	SystemLogService().addDataTracerLog(payload, 3,
		static_cast<uint64_t>(dto->driverId.getValue(0)), 2, u8"修改司机");
	result->success(dto->driverId);
	return result;
}

Int64JsonVO::Wrapper DriverController::executeRemove(const Int64& driverId ,
	const PayloadDTO& payload)
{
	auto result = Int64JsonVO::createShared();

	if(!driverId || driverId <= 0)
	{
		result->setStatus(ResultStatus(ZH_WORDS_GETTER("driver.error.driver-id") , 9995));
		return result;
	}

	const std::string param = "driverId=" + std::to_string(driverId.getValue(0));
	const auto serviceError = DriverService().removeDriver(driverId.getValue(0) , payload);
	const bool succeeded = serviceError.empty();
	// 向系统日志服务上报操作日志和单据日志
	SystemLogService().addOperateLog(payload, u8"司机", u8"删除司机",
		"/driver", "DELETE", param, succeeded, serviceError);
	if(!succeeded)
	{
		result->setStatus(ResultStatus(serviceError , 9995));
		return result;
	}

	SystemLogService().addDataTracerLog(payload, 3,
		static_cast<uint64_t>(driverId.getValue(0)), 3, u8"删除司机");
	result->success(driverId);
	return result;
}

Int64JsonVO::Wrapper DriverController::executeAudit(const DriverAuditDTO::Wrapper& dto ,
	const PayloadDTO& payload)
{
	auto result = Int64JsonVO::createShared();

	if(!dto)
	{
		result->setStatus(ResultStatus(ZH_WORDS_GETTER("driver.error.body") , 9995));
		return result;
	}

	auto error = dto->validate();
	if(!error.empty())
	{
		result->setStatus(ResultStatus(error , 9995));
		return result;
	}

	const auto serialized = getDefaultObjectMapper()->writeToString(dto);
	const std::string param = serialized ? *serialized : std::string();
	const auto serviceError = DriverService().auditDriver(dto , payload);
	const bool succeeded = serviceError.empty();
	// 向系统日志服务上报操作日志和单据日志
	SystemLogService().addOperateLog(payload, u8"司机", u8"审核司机",
		"/driver/audit", "POST", param, succeeded, serviceError);
	if(!succeeded)
	{
		result->setStatus(ResultStatus(serviceError , 9995));
		return result;
	}

	SystemLogService().addDataTracerLog(payload, 3,
		static_cast<uint64_t>(dto->driverId.getValue(0)), 4, u8"审核司机");
	result->success(dto->driverId);
	return result;
}
