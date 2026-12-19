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
#ifndef _CONTACT_CUSTOMER_DO_H_
#define _CONTACT_CUSTOMER_DO_H_

#include "../DoInclude.h"
#include <cstdint>

//联系客服表 t_contact_customer 的数据对象，与 c8 组保持一致
class ContactCustomerDO : public BaseDO
{
	MYSQL_SYNTHESIZE(uint64_t, contactId, ContactId);
	MYSQL_SYNTHESIZE(string, contactName, ContactName);
	MYSQL_SYNTHESIZE(string, contactPhone, ContactPhone);
	MYSQL_SYNTHESIZE(string, contactContent, ContactContent);
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	MYSQL_SYNTHESIZE(int32_t, createUserType, CreateUserType);
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	ContactCustomerDO() : BaseDO("t_contact_customer")
	{
		MYSQL_ADD_FIELD_PK("contact_id", "ull", contactId);
		MYSQL_ADD_FIELD("contact_name", "s", contactName);
		MYSQL_ADD_FIELD("contact_phone", "s", contactPhone);
		MYSQL_ADD_FIELD("contact_content", "s", contactContent);
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<ContactCustomerDO> PtrContactCustomerDO;

#endif // !_CONTACT_CUSTOMER_DO_H_
