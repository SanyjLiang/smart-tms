#pragma once

#ifndef _DRIVER_BANK_DO_
#define _DRIVER_BANK_DO_

#include "../DoInclude.h"

/**
 * Driver bank card DO, one DO maps to one table.
 */
class DriverBankDO : public BaseDO
{
	MYSQL_SYNTHESIZE(long long , bankId , BankId);
	MYSQL_SYNTHESIZE(long long , driverId , DriverId);
	MYSQL_SYNTHESIZE(string , bankType , BankType);
	MYSQL_SYNTHESIZE(string , bankName , BankName);
	MYSQL_SYNTHESIZE(string , bankBranchName , BankBranchName);
	MYSQL_SYNTHESIZE(string , accountName , AccountName);
	MYSQL_SYNTHESIZE(string , bankAccount , BankAccount);
	MYSQL_SYNTHESIZE(string , bankCardFrontAttachment , BankCardFrontAttachment);
	MYSQL_SYNTHESIZE(int , defaultFlag , DefaultFlag);
	MYSQL_SYNTHESIZE(int , taxpayerFlag , TaxpayerFlag);
	MYSQL_SYNTHESIZE(int , deletedFlag , DeletedFlag);
	MYSQL_SYNTHESIZE(long long , createUserId , CreateUserId);
	MYSQL_SYNTHESIZE(string , createUserName , CreateUserName);
	MYSQL_SYNTHESIZE(int , createUserType , CreateUserType);
	MYSQL_SYNTHESIZE(string , createUserTypeDesc , CreateUserTypeDesc);
	MYSQL_SYNTHESIZE(string , createTime , CreateTime);
	MYSQL_SYNTHESIZE(string , updateTime , UpdateTime);

public:
	DriverBankDO() : BaseDO("t_driver_bank")
	{
		MYSQL_ADD_FIELD_PK("bank_id" , "ll" , bankId);
		MYSQL_ADD_FIELD("driver_id" , "ll" , driverId);
		MYSQL_ADD_FIELD("bank_type" , "s" , bankType);
		MYSQL_ADD_FIELD("bank_name" , "s" , bankName);
		MYSQL_ADD_FIELD("bank_branch_name" , "s" , bankBranchName);
		MYSQL_ADD_FIELD("account_name" , "s" , accountName);
		MYSQL_ADD_FIELD("bank_account" , "s" , bankAccount);
		MYSQL_ADD_FIELD("bank_card_front_attachment" , "s" , bankCardFrontAttachment);
		MYSQL_ADD_FIELD("default_flag" , "i" , defaultFlag);
		MYSQL_ADD_FIELD("taxpayer_flag" , "i" , taxpayerFlag);
		MYSQL_ADD_FIELD("deleted_flag" , "i" , deletedFlag);
		MYSQL_ADD_FIELD("create_user_id" , "ll" , createUserId);
		MYSQL_ADD_FIELD("create_user_name" , "s" , createUserName);
		MYSQL_ADD_FIELD("create_user_type" , "i" , createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc" , "s" , createUserTypeDesc);
		MYSQL_ADD_FIELD("create_time" , "s" , createTime);
		MYSQL_ADD_FIELD("update_time" , "s" , updateTime);
	}
};

typedef std::shared_ptr<DriverBankDO> PtrDriverBankDO;

#endif // !_DRIVER_BANK_DO_
