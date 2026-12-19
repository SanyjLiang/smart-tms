/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
 @Date: 2026/11/19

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
#include "oatpp/core/base/Environment.hpp"
#include <exception>
#include <string>
#include "service/waybill/WaybillService.h"
#include "StringUtil.h"
#include "service/waybill/syslog/SystemLogApiClient.h"
#include "dao/waybill/WaybillDAO.h"
#include "oatpp/parser/json/mapping/ObjectMapper.hpp"
#include "oatpp/core/macro/component.hpp"
#include <charconv>
#include <cstdint>
#include <stdexcept>
#include <string_view>
#include "oatpp/web/client/HttpRequestExecutor.hpp"

namespace {
    template<class Integer>
    Integer parseInteger(std::string_view text)
    {
        if (text.empty()) {
            throw std::runtime_error("Missing numeric value.");
        }

        Integer value = 0;
        const auto* end = text.data() + text.size();
        const auto result = std::from_chars(text.data(), end, value);
        if (result.ec != std::errc{} || result.ptr != end) {
            throw std::runtime_error("Invalid numeric value.");
        }
        return value;
    }

    WaybillLogDictionaryValue readLogDictionaryValue(
        const std::string& keyCode, const std::string& valueName)
    {
        WaybillDAO dao;
        const auto value = dao.selectLogDictionaryValue(keyCode, valueName);
        if (!value) {
            throw std::runtime_error("Dictionary value not found: " + keyCode + "/" + valueName);
        }
        return *value;
    }

    void writeWaybillDocumentLog(
        std::int64_t waybillId,
        const PayloadDTO& payload,
        const std::string& operationName,
        const std::string& operationContent,
        const oatpp::String& extraData = {})
    {
        OATPP_COMPONENT(
            std::shared_ptr<oatpp::web::client::HttpRequestExecutor>,
            executor, "syslog");
        OATPP_COMPONENT(
            std::shared_ptr<oatpp::data::mapping::ObjectMapper>, mapper);

        if (!executor) {
            throw std::runtime_error("Syslog endpoint is not configured.");
        }

        const auto business = readLogDictionaryValue(
            "c1_test_syslog_business_type", ZH_WORDS_GETTER("waybill.tag"));
        const auto operation = readLogDictionaryValue(
            "c1_test_syslog_operate_type", operationName);

        const auto operatorId = parseInteger<std::int64_t>(payload.getId());
        if (operatorId <= 0 || payload.getUsername().empty() ||
            payload.getUserType() <= 0 || payload.getUserTypeDesc().empty()) {
            throw std::runtime_error("Incomplete syslog operator information.");
        }

        auto body = DataTracerAddDTO::createShared();
        body->businessId = waybillId;
        body->businessType = parseInteger<std::int32_t>(business.code);
        body->businessTypeDesc = business.name;
        body->operateType = parseInteger<std::int32_t>(operation.code);
        body->operateTypeDesc = operation.name;
        body->operateContent = operationContent;
        body->operatorId = operatorId;
        body->operatorName = payload.getUsername();
        body->operatorType = payload.getUserType();
        body->operatorTypeDesc = payload.getUserTypeDesc();
        body->extraData = extraData;

        const auto client = SystemLogApiClient::createShared(executor, mapper);
        const auto token = PayloadDTO::getTokenPrefix() + payload.getToken();
        const auto response = client->addDataTracerLog(token, body);

        if (!response || response->getStatusCode() < 200 ||
            response->getStatusCode() >= 300) {
            throw std::runtime_error("Syslog HTTP request failed.");
        }

        const auto reply = response->readBodyToDto<StringJsonVO::Wrapper>(mapper);
        if (!reply || !reply->code || *reply->code != 10000 ||
            !reply->data || *reply->data != "ok") {
            throw std::runtime_error("J2 rejected the document log.");
        }
    }

    void writeLeadSealLog(
        const LeadSealUpdateResult& result, const PayloadDTO& payload)
    {
        auto extra = LeadSealExtraDataDTO::createShared();
        extra->objectClass = "Waybill";
        extra->before = LeadSealSnapshotDTO::createShared();
        extra->after = LeadSealSnapshotDTO::createShared();

        if (result.oldSealNumber) {
            extra->before->leadSealNumber = *result.oldSealNumber;
        }
        extra->after->leadSealNumber = result.newSealNumber;

        auto extraMapper = oatpp::parser::json::mapping::ObjectMapper::createShared();
        extraMapper->getSerializer()->getConfig()->includeNullFields = true;

        writeWaybillDocumentLog(
            result.waybillId,
            payload,
            ZH_WORDS_GETTER("waybill.document-log.update-name"),
            ZH_WORDS_GETTER("waybill.mod-lead-seal.summary"),
            extraMapper->writeToString(extra)
        );
    }
}

WaybillSealJsonVO::Wrapper WaybillController::executeModifySeal(
    const WaybillSealDTO::Wrapper& dto,
    const PayloadDTO& payload
)
{
    auto jvo = WaybillSealJsonVO::createShared();

    try {
        // 对传入的铅封号字符串进行对空格剪枝的操作
        if (dto && dto->leadSealNumber) {
            std::string leadSealNumber = *dto->leadSealNumber;
            StringUtil::trim(&leadSealNumber);
            dto->leadSealNumber = leadSealNumber;
        }
        // 先判断请求体是否存在，再校验运单号和铅封号
        const std::string error = dto ? dto->validate() : ZH_WORDS_GETTER("waybill.validation.request-body-required");
        if (!error.empty()) {
            jvo->init(nullptr, RS_PARAMS_INVALID);
            jvo->message = error;
            return jvo;
        }

        // 改铅封号的 Service
        std::string serviceError;
        const auto result = WaybillService().modifyLeadSeal(dto, serviceError);
        if (!result) {
            jvo->fail(nullptr);
            jvo->message = serviceError;
            return jvo;
        }

        if (result->changed) {
            try {
                writeLeadSealLog(*result, payload);
            }
            catch (const std::exception& e) {
                OATPP_LOGE("WaybillController", "Failed to write seal change log: %s", e.what());
            }
        }

        auto data = WaybillSealVO::createShared();
        data->waybillId = static_cast<std::uint64_t>(result->waybillId);
        data->leadSealNumber = result->newSealNumber;
        data->updateTime = result->updateTime;
        jvo->success(data);
        jvo->message = ZH_WORDS_GETTER("waybill.mod-lead-seal.success");
    }
    catch (const std::exception& e) {
        OATPP_LOGE("WaybillController", "executeModifySeal: %s", e.what());
        jvo->init(nullptr, RS_SERVER_ERROR);
    }

    return jvo;
}

void WaybillController::recordOperation(
    const IncomingRequest& request,
    const PayloadDTO& payload,
    const std::string& content,
    const NoDataJsonVO& result)
{
    try {
        OATPP_COMPONENT(
            std::shared_ptr<oatpp::web::client::HttpRequestExecutor>,
            executor, "syslog");
        OATPP_COMPONENT(
            std::shared_ptr<oatpp::data::mapping::ObjectMapper>, mapper);

        if (!executor) {
            throw std::runtime_error("Syslog endpoint is not configured.");
        }

        const auto operatorId = parseInteger<std::int64_t>(payload.getId());
        const auto operatorName = payload.getUsername();
        const auto enterpriseId = payload.getEnterpriseId();

        if (operatorId <= 0 || operatorName.empty() || enterpriseId <= 0) {
            throw std::runtime_error("Incomplete operation log user information.");
        }

        const bool success = result.code &&
            *result.code == RS_SUCCESS.getCode();

        const auto& requestLine = request.getStartingLine();
        const auto requestPath = requestLine.path.toString().getValue("");

        auto body = OperatorLogAddDTO::createShared();
        body->operateUserId = operatorId;
        body->operateUserName = operatorName;
        body->enterpriseId = enterpriseId;
        body->module = ZH_WORDS_GETTER("waybill.tag");
        body->content = content;
        body->url = requestPath.substr(0, requestPath.find('?'));
        body->method = requestLine.method.toString();
        body->successFlag = success ? 1 : 0;

        if (!success) {
            body->failReason = result.message.getValue("Waybill operation failed.");
        }

        const auto client = SystemLogApiClient::createShared(executor, mapper);
        const auto token = PayloadDTO::getTokenPrefix() + payload.getToken();
        const auto response = client->addOperatorLog(token, body);

        if (!response || response->getStatusCode() < 200 ||
            response->getStatusCode() >= 300) {
            throw std::runtime_error("Operator log HTTP request failed.");
        }

        const auto reply = response->readBodyToDto<Int64JsonVO::Wrapper>(mapper);
        if (!reply || !reply->code || *reply->code != RS_SUCCESS.getCode() ||
            !reply->data || *reply->data <= 0) {
            throw std::runtime_error("J2 rejected the operation log.");
        }
    }
    catch (const std::exception& e) {
        OATPP_LOGE(
            "WaybillController", "Failed to write operation log: %s", e.what()
        );
    }
}

WaybillLoadUnloadJsonVO::Wrapper WaybillController::executeAddLoadUnload(
	const WaybillLoadUnloadAddDTO::Wrapper& dto, const PayloadDTO& payload
)
{
    auto jvo = WaybillLoadUnloadJsonVO::createShared();

    try {
        // 校验运单号、装卸类型和共用的装卸货字段
        const std::string error = dto ? dto->validate() : ZH_WORDS_GETTER("waybill.validation.request-body-required");
        if (!error.empty()) {
            jvo->init(nullptr, RS_PARAMS_INVALID);
            jvo->message = error;
            return jvo;
        }

        // 新增装卸货的 Service
        std::string serviceError;
        const auto result = WaybillService().addLoadUnload(dto, payload, serviceError);
        if (result) {
            if (result->changed) {
                try {
                    writeWaybillDocumentLog(
                        result->waybillId,
                        payload,
                        ZH_WORDS_GETTER("waybill.document-log.save-name"),
                        ZH_WORDS_GETTER("waybill.add-load-unload.summary")
                    );
                }
                catch (const std::exception& e) {
                    OATPP_LOGE("WaybillController",
                        "Failed to write load/unload add log: %s", e.what());
                }
            }

            jvo->success(result->data);
            jvo->message = ZH_WORDS_GETTER("waybill.add-load-unload.success");
        }
        else {
            jvo->fail(nullptr);
            jvo->message = serviceError;
        }
    }
    catch (const std::invalid_argument& e) {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        jvo->message = e.what();
    }
    catch (const std::exception& e) {
        OATPP_LOGE("WaybillController", "executeAddLoadUnload: %s", e.what());
        jvo->init(nullptr, RS_SERVER_ERROR);
    }

    return jvo;
}

WaybillLoadUnloadJsonVO::Wrapper WaybillController::executeModifyLoadUnload(
	const WaybillLoadUnloadModifyDTO::Wrapper& dto, const PayloadDTO& payload
)
{
    auto jvo = WaybillLoadUnloadJsonVO::createShared();

    try {
        // 校验装卸货记录 ID 和共用的装卸货字段
        const std::string error = dto ? dto->validate() : ZH_WORDS_GETTER("waybill.validation.request-body-required");
        if (!error.empty()) {
            jvo->init(nullptr, RS_PARAMS_INVALID);
            jvo->message = error;
            return jvo;
        }

        // 修改装卸货的 Service
        std::string serviceError;
        const auto result = WaybillService().modifyLoadUnload(dto, payload, serviceError);
        if (result) {
            if (result->changed) {
                try {
                    writeWaybillDocumentLog(
                        result->waybillId,
                        payload,
                        ZH_WORDS_GETTER("waybill.document-log.update-name"),
                        ZH_WORDS_GETTER("waybill.modify-load-unload.summary")
                    );
                }
                catch (const std::exception& e) {
                    OATPP_LOGE("WaybillController",
                        "Failed to write load/unload update log: %s", e.what());
                }
            }

            jvo->success(result->data);
            jvo->message = ZH_WORDS_GETTER("waybill.modify-load-unload.success");
        }
        else {
            jvo->fail(nullptr);
            jvo->message = serviceError;
        }
    }
    catch (const std::invalid_argument& e) {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        jvo->message = e.what();
    }
    catch (const std::exception& e) {
        OATPP_LOGE("WaybillController", "executeModifyLoadUnload: %s", e.what());
        jvo->init(nullptr, RS_SERVER_ERROR);
    }

    return jvo;
}