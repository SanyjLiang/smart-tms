#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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
#ifndef _CONTACT_CUSTOMER_SERVICE_H_
#define _CONTACT_CUSTOMER_SERVICE_H_

#include "domain/dto/contact_customer_dto.hpp"
#include "domain/dto/PayloadDTO.h"

class ContactCustomerService
{
public:
    /**
     * Submit one contact customer message.
     * The message is stored as a feedback record of the current login user.
     * @param dto message form
     * @param payload current login user
     * @return generated record id
     */
    std::string submit(const ContactCustomerSubmitDTO::Wrapper& dto, const PayloadDTO& payload);
};

#endif // !_CONTACT_CUSTOMER_SERVICE_H_
