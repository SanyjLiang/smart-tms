
#pragma once
//你好
#ifndef _DRIVER_BANK_DO_
#define _DRIVER_BANK_DO_


#include "../DoInclude.h"


class DriverBankDO: public BaseDO
{
	// 编号
	MYSQL_SYNTHESIZE(string, id, Id);
	//银行名
	MYSQL_SYNTHESIZE(string, bankName, BankName);
	//司机名
	MYSQL_SYNTHESIZE(string, accountName, AccountName);
	//卡号
	MYSQL_SYNTHESIZE(string, BankAccount, BankAccount);
public:
	DriverBankDO() :BaseDO("t_driver_bank")
	{
		MYSQL_ADD_FIELD_PK("driver_id");
		MYSQL_ADD_FIELD("bank_name", "s", bankName);
		MYSQL_ADD_FIELD("account_name", "s", accountName);
		MYSQL_ADD_FIELD("bank_account", "s", BankAccount);
	}
};

typedef std::shared_ptr<DriverBankDO> DriverBankDO;
#endif // !_DRIVER_BANK_VO_