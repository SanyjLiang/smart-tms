#pragma once
#ifndef _CONTACT_CUSTOMER_SERVICE_VO_H_
#define _CONTACT_CUSTOMER_SERVICE_VO_H_

#include "domain/GlobalInclude.h"
#include "domain/dto/ContactCustomerServiceDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class ContactCustomerServiceJsonVO
    : public JsonVO<ContactCustomerServiceDTO::Wrapper>
{
    DTO_INIT(
        ContactCustomerServiceJsonVO,
        JsonVO<ContactCustomerServiceDTO::Wrapper>
    );
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CONTACT_CUSTOMER_SERVICE_VO_H_
