#pragma once
#ifndef _CONTACT_CUSTOMER_SERVICE_DAO_
#define _CONTACT_CUSTOMER_SERVICE_DAO_

#include "BaseDAO.h"
#include "domain/do/shiyue/SystemConfigDO.h"

class ContactCustomerServiceDAO : public BaseDAO
{
public:
    PtrSystemConfigDO selectPhoneConfig();
};

#endif // !_CONTACT_CUSTOMER_SERVICE_DAO_
