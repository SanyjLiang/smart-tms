#pragma once

#ifndef TMS_C6_CUSTOMER_SERVICE_CONTROLLER_H
#define TMS_C6_CUSTOMER_SERVICE_CONTROLLER_H

#include "domain/dto/cg/CustomerServiceDTO.h"
#include "domain/vo/BaseJsonVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("mine.tag")

class CustomerServiceController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(CustomerServiceController);

public:
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("mine.add-customer-service.summary"), submitContactCustomer,
        StringJsonVO::Wrapper, API_TAG,
        info->addConsumes<ContactCustomerSubmitDTO::Wrapper>("application/json");
    );
    API_HANDLER_ENDPOINT_AUTH(
        API_M_POST, "/app/common/mine/add-customer-service", submitContactCustomer,
        BODY_DTO(ContactCustomerSubmitDTO::Wrapper, dto), execSubmitContactCustomer(dto, authObject->getPayload())
    );

private:
    StringJsonVO::Wrapper execSubmitContactCustomer(const ContactCustomerSubmitDTO::Wrapper& dto,
                                                    const PayloadDTO& payload);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif
