/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
 @Date: 2026/11/26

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
#include "DataSelectionController_Zone.h"
#include "service/dataSelection/DataSelectionService_Zone.h"
#include "domain/query/dataSelection/DataSelectionValidation.h"
#include "service/dataSelection/ZoneOperationLog.h"
#include <algorithm>

namespace {
oatpp::String parameter(const QueryParams& parameters, const std::string& name)
{
    const auto entries = parameters.getAll();
    oatpp::String value;
    for (const auto& entry : entries) {
        if (entry.first.toString() == name) {
            if (value) throw std::invalid_argument("Duplicate query parameter");
            auto encoded = entry.second.toString().getValue("");
            const auto isHex = [](char character) {
                return (character >= '0' && character <= '9') ||
                    (character >= 'a' && character <= 'f') ||
                    (character >= 'A' && character <= 'F');
            };
            for (size_t index = 0; index < encoded.size(); ++index) {
                if (encoded[index] == '%') {
                    if (index + 2 >= encoded.size() || !isHex(encoded[index + 1]) ||
                        !isHex(encoded[index + 2])) {
                        throw std::invalid_argument("Invalid query percent escape");
                    }
                    index += 2;
                }
            }
            // Decode form-style spaces before percent escapes so %2B stays a plus.
            std::replace(encoded.begin(), encoded.end(), '+', ' ');
            value = URIUtil::urlDecode(encoded);
        }
    }
    return value;
}

std::string boundedText(const oatpp::String& value, size_t maximum = 200)
{
    const auto text = value.getValue("");
    if (text.size() > maximum || text.find('\0') != std::string::npos)
        throw std::invalid_argument("Invalid text query parameter");
    return text;
}
}

void DataSelectionController_Zone::recordOperation(const std::shared_ptr<IncomingRequest>& request,
    const PayloadDTO& payload, const char* method, int32_t resultCode)
{
    try {
        auto parameters = oatpp::Fields<oatpp::String>::createShared();
        for (const char* name : {"dictKeyCode", "keyword", "parentCode", "areaName", "pageIndex", "pageSize", "consignor"}) {
            try {
                auto value = parameter(request->getQueryParameters(), name);
                if (value) parameters->push_back({name, boundedText(value)});
            } catch (const std::invalid_argument&) {
                parameters->push_back({name, "<invalid>"});
            }
        }
        const std::string path = std::string("/app/common/data-selection/") + method;
        ZoneOperationLog::write(payload, request->getHeader("Authorization"), path.c_str(), method, parameters, resultCode);
    } catch (...) {
        OATPP_LOGW("ZoneOperationLog", "Operation log preparation failed");
    }
}

DictionaryValueJsonVO::Wrapper DataSelectionController_Zone::execQueryDictionaryNames(const QueryParams& queryParams)
{
    auto result = DictionaryValueJsonVO::createShared();
    try {
        auto query = DictionaryValueQuery::createShared();
        query->dictKeyCode = boundedText(parameter(queryParams, "dictKeyCode"));
        if (DataSelectionValidation::trim(query->dictKeyCode.getValue("")).empty())
            throw std::invalid_argument("Missing dictionary key code");
        query->keyword = boundedText(parameter(queryParams, "keyword"));
        result->success(DataSelectionService_Zone().listDictionary(query));
    } catch (const std::invalid_argument&) {
        result->init(nullptr, RS_PARAMS_INVALID);
    } catch (const std::exception&) {
        OATPP_LOGE("DataSelection", "Dictionary query failed");
        result->init(nullptr, RS_SERVER_ERROR);
    }
    return result;
}

AreaNameJsonVO::Wrapper DataSelectionController_Zone::execQueryAreaChildren(const QueryParams& queryParams)
{
    auto result = AreaNameJsonVO::createShared();
    try {
        auto query = AreaChildrenQuery::createShared();
        const auto parent = parameter(queryParams, "parentCode");
        if (parent) query->parentCode = parent;
        query->areaName = boundedText(parameter(queryParams, "areaName"));
        DataSelectionValidation::number(query->parentCode.getValue(""), UINT32_MAX, true);
        result->success(DataSelectionService_Zone().listAreaChildren(query));
    } catch (const std::invalid_argument&) {
        result->init(nullptr, RS_PARAMS_INVALID);
    } catch (const std::exception&) {
        OATPP_LOGE("DataSelection", "Area query failed");
        result->init(nullptr, RS_SERVER_ERROR);
    }
    return result;
}

ShipperNamePageJsonVO::Wrapper DataSelectionController_Zone::execQueryShipperNames(
    const QueryParams& queryParams, const PayloadDTO& payload)
{
    auto result = ShipperNamePageJsonVO::createShared();
    if (payload.getId().empty() || payload.getEnterpriseId() <= 0) {
        result->init(nullptr, RS_FORBIDDEN);
        return result;
    }
    try {
        auto query = ShipperNameQuery::createShared();
        const auto pageIndex = parameter(queryParams, "pageIndex");
        const auto pageSize = parameter(queryParams, "pageSize");
        if (pageIndex) query->pageIndex = DataSelectionValidation::number(pageIndex.getValue(""), UINT64_MAX);
        if (pageSize) query->pageSize = DataSelectionValidation::number(pageSize.getValue(""), 100);
        if ((query->pageIndex.getValue(1) - 1) > UINT64_MAX / query->pageSize.getValue(1)) {
            throw std::invalid_argument("Pagination offset overflows");
        }
        query->consignor = boundedText(parameter(queryParams, "consignor"));
        result->success(DataSelectionService_Zone().listShippers(query, payload));
    } catch (const std::invalid_argument&) {
        result->init(nullptr, RS_PARAMS_INVALID);
    } catch (const std::exception&) {
        OATPP_LOGE("DataSelection", "Shipper query failed; check database and approval configuration");
        result->init(nullptr, RS_SERVER_ERROR);
    }
    return result;
}
