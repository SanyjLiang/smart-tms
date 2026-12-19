#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
 @Date: 2026/12/13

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
#ifndef _ZONE_OPERATION_LOG_H_
#define _ZONE_OPERATION_LOG_H_
#include "controller/ApiDeclarativeServicesHelper.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/query/dataSelection/DataSelectionValidation.h"
#include <algorithm>

class ZoneOperationLog {
public:
    // A failed audit write must not replace a completed business response.
    // Warnings contain no token, query values, or database exception details.
    static void write(const PayloadDTO& payload, const oatpp::String& authorization,
        const char* path, const char* method, const oatpp::Fields<oatpp::String>& parameters,
        int32_t resultCode) noexcept {
        try {
            auto dto = ZoneOperateLogDTO::createShared();
            dto->operateUserId = static_cast<int64_t>(DataSelectionValidation::number(payload.getId(), INT64_MAX));
            if (payload.getEnterpriseId() <= 0) throw std::runtime_error("Missing log enterprise identity");
            dto->enterpriseId = payload.getEnterpriseId();
            const auto name = payload.getUsername();
            const auto characters = std::count_if(name.begin(), name.end(), [](unsigned char c) {
                return (c & 0xC0) != 0x80;
            });
            if (name.empty() || characters > 50)
                throw std::runtime_error("Invalid log user name");
            dto->operateUserName = payload.getUsername();
            dto->module = "common.data-selection";
            dto->successFlag = resultCode == 10000 ? 1 : 0;
            dto->url = path;
            dto->method = method;
            dto->content = "GET data-selection query";
            if (resultCode != 10000) dto->failReason = "Business response code " + std::to_string(resultCode);
            API_CLIENT_CREATE(client, mapper, ZoneLogApiClient, "zone-syslog");
            dto->param = mapper->writeToString(parameters);
            auto response = client->add(authorization, dto);
            if (!response || response->getStatusCode() != 200)
                throw std::runtime_error("Syslog HTTP rejection");
            auto result = response->readBodyToDto<ZoneLogJsonVO::Wrapper>(mapper);
            if (!result || result->code.getValue(0) != 10000)
                throw std::runtime_error("Syslog business rejection");
        } catch (...) {
            OATPP_LOGW("ZoneOperationLog", "Operation log delivery failed for %s", path);
        }
    }
};
#endif
