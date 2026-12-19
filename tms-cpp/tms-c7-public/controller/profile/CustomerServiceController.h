#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: kk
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
#ifndef PROFILE_CUSTOMERSERVICE_CONTROLLER_H
#define PROFILE_CUSTOMERSERVICE_CONTROLLER_H

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/profile/CustomerServiceDTO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("profile.tags.t1")

class CustomerServiceController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(CustomerServiceController);
public:
    // 声明联系客服留言接口契约与鉴权要求
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("profile.customer-service.summary"),
        addCustomerService, StringJsonVO::Wrapper, API_TAG,
        info->description = ZH_WORDS_GETTER("profile.customer-service.description");
        info->addConsumes<CustomerServiceDTO::Wrapper>("application/json");
        auto dto = CustomerServiceDTO::createShared();
        dto->content = ZH_WORDS_GETTER("profile.customer-service.example");
        info->body.addExample("example", dto);
        auto example = StringJsonVO::createShared();
        example->success("1001");
        info->responses.at(Status::CODE_200).addExample("success", example);
    );

    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/mine/add-customer-service", addCustomerService,
        BODY_DTO(CustomerServiceDTO::Wrapper, dto), execAddCustomerService(dto, authObject->getPayload()));

private:
    StringJsonVO::Wrapper execAddCustomerService(
        const CustomerServiceDTO::Wrapper& dto, const PayloadDTO& creator);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // PROFILE_CUSTOMERSERVICE_CONTROLLER_H
