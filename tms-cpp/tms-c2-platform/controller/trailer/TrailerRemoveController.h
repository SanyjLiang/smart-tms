#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/11/22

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

#include "domain/dto/trailer/TrailerRemoveDTO.h"
#include "domain/vo/NoDataJsonVO.h"

#include "service/trailer/TrailerRemoveService.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

class TrailerRemoveController : public oatpp::web::server::api::ApiController
{
public:
    explicit TrailerRemoveController(std::shared_ptr<ObjectMapper> objectMapper,
        std::shared_ptr<TrailerRemovalService> service = std::make_shared<TrailerRemoveService>())
        : ApiController(objectMapper), service(std::move(service))
    {
        setDefaultAuthorizationHandler(std::make_shared<CustomerAuthorizeHandler>());
    }

    static std::shared_ptr<TrailerRemoveController> createShared(
        OATPP_COMPONENT(std::shared_ptr<ObjectMapper>, objectMapper),
        std::shared_ptr<TrailerRemovalService> service = std::make_shared<TrailerRemoveService>())
    {
        return std::make_shared<TrailerRemoveController>(objectMapper, std::move(service));
    }

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("trailer.remove.summary"), removeTrailer,
        NoDataJsonVO::Wrapper, ZH_WORDS_GETTER("trailer.tag"),
        info->description = ZH_WORDS_GETTER("trailer.remove.description");
        auto request = TrailerRemoveDTO::createShared();
        request->bracketIdList = {1001};
        info->body.name = "dto";
        info->body.required = true;
        info->body.type = TrailerRemoveDTO::Wrapper::Class::getType();
        info->bodyContentType = "application/json";
        info->body.addExample("example", request);
        addExamples(info);
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_DEL, "/trailer/remove-trailer", removeTrailer,
        REQUEST(std::shared_ptr<IncomingRequest>, request), execRemoveTrailer(request, authObject->getPayload()));

private:
    const std::shared_ptr<TrailerRemovalService> service;

    static void addExamples(const std::shared_ptr<oatpp::web::server::api::Endpoint::Info>& info);
    NoDataJsonVO::Wrapper execRemoveTrailer(const std::shared_ptr<IncomingRequest>& request,
        const PayloadDTO& actor);
};

#include OATPP_CODEGEN_END(ApiController)
