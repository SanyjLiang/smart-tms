/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/11/23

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
#include "WaybillCargoController.h"
#include "StrictJsonRequest.h"
#include "service/systemlog/SystemLogService.h"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <string_view>

namespace {
constexpr v_int64 EXAMPLE_WAYBILL_ID = 1001;
constexpr v_int64 EXAMPLE_VOUCHER_ID = 2001;

template<class ResponseVO>
typename ResponseVO::Wrapper responseWithStatus(const ResultStatus& status)
{
    auto result = ResponseVO::createShared();
    result->init({}, status);
    return result;
}

template<class ResponseVO>
void addCommonExamples(
    const std::shared_ptr<oatpp::web::server::api::Endpoint::Info>& info,
    const oatpp::Any& request, oatpp::data::mapping::type::Type* type)
{
    info->description = ZH_WORDS_GETTER("waybill.cargo-write.description");
    info->body.name = "dto";
    info->body.required = true;
    info->body.type = type;
    info->bodyContentType = "application/json";
    info->body.addExample("default", request);
    auto& response = info->responses.at(oatpp::web::protocol::http::Status::CODE_200);
    response.addExample("success", responseWithStatus<ResponseVO>(RS_SUCCESS));
    response.addExample("invalidParameters", responseWithStatus<ResponseVO>(RS_PARAMS_INVALID));
    response.addExample("serverError", responseWithStatus<ResponseVO>(RS_SERVER_ERROR));
    response.addExample("serviceUnavailable", responseWithStatus<ResponseVO>(RS_SERVER_BUSY));
}

bool isDigit(char ch)
{
    return ch >= '0' && ch <= '9';
}

bool digits(std::string_view text)
{
    return !text.empty() && std::all_of(text.begin(), text.end(), isDigit);
}

bool validOperationTime(const oatpp::String& value)
{
    if (!value || value->size() != 19) {
        return false;
    }
    const std::string_view text(*value);
    if (text[4] != '-' || text[7] != '-' || text[10] != ' ' ||
        text[13] != ':' || text[16] != ':') {
        return false;
    }

    const auto number = [&text](size_t offset, size_t length) {
        const auto part = text.substr(offset, length);
        if (!digits(part)) {
            return -1;
        }
        int result = 0;
        std::from_chars(part.data(), part.data() + part.size(), result);
        return result;
    };
    const int year = number(0, 4);
    const int month = number(5, 2);
    const int day = number(8, 2);
    const int hour = number(11, 2);
    const int minute = number(14, 2);
    const int second = number(17, 2);
    if (year < 1000 || month < 1 || month > 12 || day < 1 ||
        hour < 0 || hour > 23 || minute < 0 || minute > 59 || second < 0 || second > 59) {
        return false;
    }

    constexpr int monthDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    return day <= monthDays[month - 1] + (month == 2 && leap);
}

bool fitsText(const oatpp::String& value, size_t maxCharacters)
{
    if (!value) {
        return true;
    }
    size_t characters = 0;
    for (size_t offset = 0; offset < value->size();) {
        const auto first = static_cast<unsigned char>((*value)[offset++]);
        if (first == 0 || ++characters > maxCharacters) {
            return false;
        }
        if (first < 0x80) {
            continue;
        }
        if (first < 0xc2 || first > 0xf4) {
            return false;
        }
        const size_t remaining = first < 0xe0 ? 1 : first < 0xf0 ? 2 : 3;
        if (value->size() - offset < remaining) {
            return false;
        }
        const auto next = static_cast<unsigned char>((*value)[offset]);
        if ((first == 0xe0 && next < 0xa0) || (first == 0xed && next >= 0xa0) ||
            (first == 0xf0 && next < 0x90) || (first == 0xf4 && next >= 0x90)) {
            return false;
        }
        for (size_t index = 0; index < remaining; ++index) {
            if ((static_cast<unsigned char>((*value)[offset++]) & 0xc0) != 0x80) {
                return false;
            }
        }
    }
    return true;
}

bool splitDecimal(std::string_view text, size_t scale, std::string_view& whole, std::string_view& fraction)
{
    const auto dot = text.find('.');
    whole = text.substr(0, dot);
    fraction = dot == text.npos ? std::string_view{} : text.substr(dot + 1);
    if (!digits(whole) || (dot != text.npos && (!digits(fraction) || fraction.size() > scale))) {
        return false;
    }
    const auto nonzero = whole.find_first_not_of('0');
    whole.remove_prefix(nonzero == whole.npos ? whole.size() - 1 : nonzero);
    return true;
}

bool validCoordinate(const oatpp::String& value, int limit)
{
    if (!value || value->empty()) {
        return true;
    }
    std::string_view text(*value);
    if (text.front() == '-' || text.front() == '+') {
        text.remove_prefix(1);
    }
    std::string_view whole, fraction;
    if (!splitDecimal(text, 6, whole, fraction) || whole.size() > 3) {
        return false;
    }
    int magnitude = 0;
    std::from_chars(whole.data(), whole.data() + whole.size(), magnitude);
    return magnitude < limit || (magnitude == limit && fraction.find_first_not_of('0') == fraction.npos);
}

bool validWeight(const oatpp::Float64& value)
{
    return !value || (std::isfinite(*value) && *value >= 0.0 && *value < 1e17);
}

bool validCargo(const WaybillCargoDTO& dto)
{
    return dto.waybillId && dto.waybillId > 0 && dto.type && (dto.type == 1 || dto.type == 2) &&
        validOperationTime(dto.operateTime) && fitsText(dto.location, 100) &&
        validCoordinate(dto.longitude, 180) && validCoordinate(dto.latitude, 90) &&
        dto.attachment && !dto.attachment->empty() && fitsText(dto.attachment, 2000) &&
        fitsText(dto.sceneAttachment, 2000) &&
        fitsText(dto.poundListAttachment, 2000) && validWeight(dto.poundWeight);
}

bool validSeal(const WaybillSealEditDTO& dto)
{
    return dto.waybillId && dto.waybillId > 0 && dto.leadSealNumber &&
        dto.leadSealNumber->find_first_not_of(" \t\r\n\f\v") != std::string::npos &&
        fitsText(dto.leadSealNumber, 1000) && fitsText(dto.previousLeadSealNumber, 1000);
}

void fillCargoExample(WaybillCargoDTO& dto, v_int32 type)
{
    dto.waybillId = EXAMPLE_WAYBILL_ID;
    dto.type = type;
    dto.operateTime = type == 1 ? "2026-11-23 08:30:00" : "2026-11-23 15:30:00";
    dto.location = ZH_WORDS_GETTER("waybill.cargo-write.example-location");
    dto.longitude = "116.407400";
    dto.latitude = "39.904200";
    dto.attachment = type == 1 ? "waybill/loading.jpg" : "waybill/unloading.jpg";
    dto.poundWeight = 18.25;
}
}

void WaybillCargoController::addCargoExamples(
    const std::shared_ptr<oatpp::web::server::api::Endpoint::Info>& info, const oatpp::Any& request, oatpp::data::mapping::type::Type* type)
{
    addCommonExamples<LoadUnloadDetailJsonVO>(info, request, type);
}

void WaybillCargoController::addSealExamples(
    const std::shared_ptr<oatpp::web::server::api::Endpoint::Info>& info, const oatpp::Any& request, oatpp::data::mapping::type::Type* type)
{
    addCommonExamples<ModifyLeadSealJsonVO>(info, request, type);
}

WaybillCargoDTO::Wrapper WaybillCargoController::cargoExample()
{
    auto dto = WaybillCargoDTO::createShared();
    fillCargoExample(*dto.get(), 1);
    return dto;
}

WaybillCargoEditDTO::Wrapper WaybillCargoController::cargoEditExample()
{
    auto dto = WaybillCargoEditDTO::createShared();
    fillCargoExample(*dto.get(), 2);
    dto->voucherId = EXAMPLE_VOUCHER_ID;
    return dto;
}

WaybillSealEditDTO::Wrapper WaybillCargoController::sealExample()
{
    auto dto = WaybillSealEditDTO::createShared();
    dto->waybillId = EXAMPLE_WAYBILL_ID;
    dto->leadSealNumber = "SEAL-20261123-01";
    dto->previousLeadSealNumber = "";
    return dto;
}

template<class ResponseVO, class RequestDTO, class Validate, class Operation>
typename ResponseVO::Wrapper WaybillCargoController::execWrite(const std::shared_ptr<IncomingRequest>& request,
    const PayloadDTO& actor, const char* content, const char* url, const char* method,
    Validate validate, Operation operation)
{
    const auto dto = StrictJsonRequest::read<typename RequestDTO::Wrapper>(*request);
    if (!dto || !validate(*dto.get())) {
        return responseWithStatus<ResponseVO>(RS_PARAMS_INVALID);
    }
    if (!service) {
        return responseWithStatus<ResponseVO>(RS_SERVER_BUSY);
    }

    const auto serialized = getDefaultObjectMapper()->writeToString(dto);
    const std::string param = serialized ? *serialized : std::string();
    auto vo = ResponseVO::createShared();
    ResultStatus status = RS_SERVER_ERROR;
    bool succeeded = false;
    std::string failReason;
    try {
        const auto result = (service.get()->*operation)(*dto.get(), actor);
        status = result.status;
        succeeded = (status.getCode() == RS_SUCCESS.getCode());
        if (succeeded) {
            vo->init(result.data, status);
        } else {
            vo->init({}, status);
            failReason = status.getMessage();
        }
    } catch (const std::exception& error) {
        OATPP_LOGE("WaybillCargoController", "Waybill write failed");
        failReason = error.what();
        status = RS_SERVER_ERROR;
        vo->init({}, status);
    }
    // 向系统日志服务上报操作日志和单据日志
    SystemLogService().addOperateLog(actor, u8"运单", content, url, method, param, succeeded, failReason);
    if (succeeded && dto->waybillId && dto->waybillId > 0) {
        SystemLogService().addDataTracerLog(actor, 6,
            static_cast<uint64_t>(dto->waybillId.getValue(0)), 2, content);
    }
    return vo;
}

LoadUnloadDetailJsonVO::Wrapper WaybillCargoController::execAddWaybillCargo(
    const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& actor)
{
    return execWrite<LoadUnloadDetailJsonVO, WaybillCargoDTO>(request, actor,
        u8"新增装卸货凭证", "/app/common/waybill/add-load-unload", "POST",
        validCargo, &WaybillApiService::addCargo);
}

LoadUnloadDetailJsonVO::Wrapper WaybillCargoController::execModifyWaybillCargo(
    const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& actor)
{
    const auto validate = [](const WaybillCargoEditDTO& dto) {
        return dto.voucherId && dto.voucherId > 0 && validCargo(dto);
    };
    return execWrite<LoadUnloadDetailJsonVO, WaybillCargoEditDTO>(request, actor,
        u8"修改装卸货凭证", "/app/common/waybill/modify-load-unload", "POST",
        validate, &WaybillApiService::modifyCargo);
}

ModifyLeadSealJsonVO::Wrapper WaybillCargoController::execModifyWaybillSeal(
    const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& actor)
{
    return execWrite<ModifyLeadSealJsonVO, WaybillSealEditDTO>(request, actor,
        u8"修改铅封号", "/app/common/waybill/modify-lead-seal", "POST",
        validSeal, &WaybillApiService::modifySeal);
}
