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
#ifndef _ZONE_LOG_API_CLIENT_H_
#define _ZONE_LOG_API_CLIENT_H_
#include "oatpp/web/client/ApiClient.hpp"
#include "domain/vo/JsonVO.h"
#include OATPP_CODEGEN_BEGIN(DTO)
class ZoneOperateLogDTO : public oatpp::DTO {
    DTO_INIT(ZoneOperateLogDTO, DTO);
    DTO_FIELD(Int64, operateUserId);
    DTO_FIELD(String, operateUserName);
    DTO_FIELD(Int64, enterpriseId);
    DTO_FIELD(String, module);
    DTO_FIELD(Int32, successFlag);
    DTO_FIELD(String, url);
    DTO_FIELD(String, content);
    DTO_FIELD(String, method);
    DTO_FIELD(String, param);
    DTO_FIELD(String, failReason);
};
class ZoneLogJsonVO : public JsonVO<oatpp::Int64> {
    DTO_INIT(ZoneLogJsonVO, JsonVO<oatpp::Int64>);
};
#include OATPP_CODEGEN_END(DTO)
#include OATPP_CODEGEN_BEGIN(ApiClient)
class ZoneLogApiClient : public oatpp::web::client::ApiClient {
    API_CLIENT_INIT(ZoneLogApiClient);
    API_CALL("POST", "syslog/operate-log/add", add,
        HEADER(oatpp::String, authorization, "Authorization"),
        BODY_DTO(ZoneOperateLogDTO::Wrapper, dto));
};
#include OATPP_CODEGEN_END(ApiClient)
#endif
