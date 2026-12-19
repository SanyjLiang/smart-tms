#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/29 17:16:22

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
#ifndef _PAY_ORDER_RECEIVE_DO_
#define _PAY_ORDER_RECEIVE_DO_

#include "../DoInclude.h"
#include <memory>

/**
 * Data object of table t_pay_order_receive, it keeps the receiving bank of a
 * payable settlement.
 */
class PayOrderReceiveDO : public BaseDO
{
	MYSQL_SYNTHESIZE(uint64_t, payOrderReceiveId, PayOrderReceiveId);
	MYSQL_SYNTHESIZE(uint64_t, payOrderId, PayOrderId);
	MYSQL_SYNTHESIZE(string, receiveBankName, ReceiveBankName);
	MYSQL_SYNTHESIZE(string, receiveAccountName, ReceiveAccountName);
	MYSQL_SYNTHESIZE(string, receiveBankAccount, ReceiveBankAccount);
public:
	PayOrderReceiveDO() : BaseDO("t_pay_order_receive")
	{
		MYSQL_ADD_FIELD_PK("pay_order_receive_id", "ull", payOrderReceiveId);
		MYSQL_ADD_FIELD("pay_order_id", "ull", payOrderId);
		MYSQL_ADD_FIELD_NULLABLE("receive_bank_name", "s", receiveBankName, true);
		MYSQL_ADD_FIELD_NULLABLE("receive_account_name", "s", receiveAccountName, true);
		MYSQL_ADD_FIELD_NULLABLE("receive_bank_account", "s", receiveBankAccount, true);
	}
};

typedef std::shared_ptr<PayOrderReceiveDO> PtrPayOrderReceiveDO;

#endif // !_PAY_ORDER_RECEIVE_DO_
