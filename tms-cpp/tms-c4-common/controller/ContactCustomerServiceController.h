#pragma once
#ifndef _CONTACT_CUSTOMER_SERVICE_CONTROLLER_H_
#define _CONTACT_CUSTOMER_SERVICE_CONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/ContactCustomerServiceVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("my.tags")

class ContactCustomerServiceController
    : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(ContactCustomerServiceController);

public:
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("my.customer_service.query.summary"),
        queryCustomerService,
        ContactCustomerServiceJsonVO::Wrapper,
        API_TAG
    );

    ENDPOINT(
        API_M_GET,
        "/my/query-customer-service",
        queryCustomerService,
        API_HANDLER_AUTH_PARAME
    )
    {
        API_HANDLER_RESP_VO(executeQueryCustomerService());
    }

private:
    ContactCustomerServiceJsonVO::Wrapper executeQueryCustomerService();
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_CONTACT_CUSTOMER_SERVICE_CONTROLLER_H_
