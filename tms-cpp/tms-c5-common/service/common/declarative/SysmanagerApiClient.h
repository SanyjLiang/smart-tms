#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Youmingbigan
 @Date: 2026/12/11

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
#include "oatpp/web/client/ApiClient.hpp"
#include "ApiHelper.h"
#include <stdexcept>

#include OATPP_CODEGEN_BEGIN(DTO)

class SysmanagerDictValueNameDTO : public oatpp::DTO
{
    DTO_INIT(SysmanagerDictValueNameDTO, DTO);
    DTO_FIELD(String, valueCode);
    DTO_FIELD(String, valueName);
};

template<class T>
class SysmanagerResponseDTO : public oatpp::DTO
{
    DTO_INIT(SysmanagerResponseDTO, DTO);
    DTO_FIELD(Int32, code);
    DTO_FIELD(T, data);
};

#include OATPP_CODEGEN_END(DTO)

class SysmanagerApiClient : public oatpp::web::client::ApiClient
{
#include OATPP_CODEGEN_BEGIN(ApiClient)

    API_CLIENT_INIT(SysmanagerApiClient);

    API_CALL(API_M_GET, "sysmanager/file/query-url", queryFileUrl,
        API_HANDLER_AUTN_HEADER, QUERY(oatpp::String, fileKey));

    API_CALL(API_M_GET, "sysmanager/t-dict-value/query-dict-value-name-list", queryDictValueNames,
        API_HANDLER_AUTN_HEADER, QUERY(oatpp::String, keyCode));

#include OATPP_CODEGEN_END(ApiClient)

public:
    template<class T>
    static T readData(
        const std::shared_ptr<oatpp::web::protocol::http::incoming::Response>& response,
        const std::shared_ptr<oatpp::data::mapping::ObjectMapper>& mapper)
    {
        if (!response)
            throw std::runtime_error("Sysmanager returned no response.");
        const auto status = response->getStatusCode();
        if (status < 200 || status >= 300)
            throw std::runtime_error("Sysmanager HTTP status: " + std::to_string(status));

        auto result = response->readBodyToDto<typename SysmanagerResponseDTO<T>::Wrapper>(mapper);
        if (!result || result->code.getValue(0) != 10000 || !result->data)
            throw std::runtime_error("Sysmanager returned unsuccessful or incomplete data.");
        return result->data;
    }
};
