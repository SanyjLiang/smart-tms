#pragma once
#ifndef _DRIVER_BANK_DO_
#define _DRIVER_BANK_DO_


#include "../DoInclude.h"


class DriverBankDO : public BaseDO
{
	// 银行卡主键
	MYSQL_SYNTHESIZE(string, bankId, BankId);
	// 银行名称
	MYSQL_SYNTHESIZE(string, bankName, BankName);
	// 开户名
	MYSQL_SYNTHESIZE(string, accountName, AccountName);
	// 卡号
	MYSQL_SYNTHESIZE(string, bankAccount, BankAccount);
public:
	DriverBankDO() : BaseDO("t_driver_bank")
	{
		MYSQL_ADD_FIELD_PK("bank_id", "s", bankId);
		MYSQL_ADD_FIELD("bank_name", "s", bankName);
		MYSQL_ADD_FIELD("account_name", "s", accountName);
		MYSQL_ADD_FIELD("bank_account", "s", bankAccount);
	}
};

typedef std::shared_ptr<DriverBankDO> PtrDriverBankDO;
#endif // !_DRIVER_BANK_DO_