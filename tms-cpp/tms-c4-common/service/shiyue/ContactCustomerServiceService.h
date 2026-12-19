#pragma once
#ifndef _CONTACT_CUSTOMER_SERVICE_SERVICE_
#define _CONTACT_CUSTOMER_SERVICE_SERVICE_

#include "domain/dto/ContactCustomerServiceDTO.h"

class ContactCustomerServiceService
{
public:
    ContactCustomerServiceDTO::Wrapper getInfo();
};

#endif // !_CONTACT_CUSTOMER_SERVICE_SERVICE_
