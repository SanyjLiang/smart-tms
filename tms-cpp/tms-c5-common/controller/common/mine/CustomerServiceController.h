#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: Youmingbigan
 @Date: 2026/11/28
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
#ifndef _CUSTOMER_SERVICE_CONTROLLER_H_
#define _CUSTOMER_SERVICE_CONTROLLER_H_
#include "domain/dto/PayloadDTO.h"
#include "domain/dto/common/mine/CustomerServiceDTO.h"
#include "domain/vo/common/mine/CustomerServiceVO.h"
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("customerService.tag")
/**
 * Mobile customer service controller.
 */
class CustomerServiceController
    : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(CustomerServiceController);
public:
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("customerService.send.summary"),
        submitContactCustomer, StringJsonVO::Wrapper, API_TAG,
        info->addConsumes<CustomerServiceQuestionDTO::Wrapper>("application/json");
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/mine/add-customer-service",
        submitContactCustomer, BODY_DTO(CustomerServiceQuestionDTO::Wrapper, dto),
        execSubmitContactCustomer(dto, authObject->getPayload()));
private:
    StringJsonVO::Wrapper execSubmitContactCustomer(
        const CustomerServiceQuestionDTO::Wrapper& dto, const PayloadDTO& payload);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_CUSTOMER_SERVICE_CONTROLLER_H_
