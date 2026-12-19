#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
 @Date: 2026/12/10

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

#include "domain/dto/waybill/syslog/DataTracerAddDTO.h"
#include "domain/dto/waybill/syslog/OperatorLogAddDTO.h"
#include "oatpp/web/client/ApiClient.hpp"
#include "ApiHelper.h"

class SystemLogApiClient : public oatpp::web::client::ApiClient {
#include OATPP_CODEGEN_BEGIN(ApiClient)

    API_CLIENT_INIT(SystemLogApiClient);

    API_CALL(
        API_M_POST, "syslog/data/tracer/log/add", addDataTracerLog,
        API_HANDLER_AUTN_HEADER,
        BODY_DTO(DataTracerAddDTO::Wrapper, body)
    );

    API_CALL(
        API_M_POST, "syslog/operate-log/add", addOperatorLog,
        API_HANDLER_AUTN_HEADER,
        BODY_DTO(OperatorLogAddDTO::Wrapper, body)
    );

#include OATPP_CODEGEN_END(ApiClient)
};
