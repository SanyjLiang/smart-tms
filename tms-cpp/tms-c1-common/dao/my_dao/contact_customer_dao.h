#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: liwo
 @Date: 2026/12/13 12:40:00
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
#ifndef _CONTACT_CUSTOMER_DAO_H_
#define _CONTACT_CUSTOMER_DAO_H_

#include <sstream>
#include "BaseDAO.h"
#include "../../domain/do/contactcustomer/ContactCustomerDO.h"

//联系客服 DAO
class ContactCustomerDAO : public BaseDAO
{
public:
	//插入一条客服留言，主键由业务层生成后显式写入
	int insertContactCustomer(const ContactCustomerDO& data);
};

#endif // !_CONTACT_CUSTOMER_DAO_H_
