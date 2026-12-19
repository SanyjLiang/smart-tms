#pragma once

#ifndef _DRIVER_BANK_DO_H_
#define _DRIVER_BANK_DO_H_

#include "../DoInclude.h"
#include <cstdint>

class DriverBankDO : public BaseDO
{
    
    MYSQL_SYNTHESIZE(uint64_t, bankId, BankId);
    
    MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
    
    MYSQL_SYNTHESIZE(std::string, bankType, BankType);
    
    MYSQL_SYNTHESIZE(std::string, bankName, BankName);
    
    MYSQL_SYNTHESIZE(std::string, bankBranchName, BankBranchName);
    
    MYSQL_SYNTHESIZE(std::string, accountName, AccountName);
    
    MYSQL_SYNTHESIZE(std::string, bankAccount, BankAccount);
    
    MYSQL_SYNTHESIZE(std::string, bankCardFrontAttachment, BankCardFrontAttachment);
    
    MYSQL_SYNTHESIZE(int32_t, defaultFlag, DefaultFlag);
    
    MYSQL_SYNTHESIZE(int32_t, taxpayerFlag, TaxpayerFlag);
    
    MYSQL_SYNTHESIZE(int32_t, deletedFlag, DeletedFlag);
    
    MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
    
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    
    MYSQL_SYNTHESIZE(int32_t, createUserType, CreateUserType);
    
    MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
   
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    DriverBankDO() : BaseDO("t_driver_bank")
    {
        MYSQL_ADD_FIELD_PK("bank_id", "ull", bankId);
        MYSQL_ADD_FIELD("driver_id", "ull", driverId);
        MYSQL_ADD_FIELD("bank_type", "s", bankType);
        MYSQL_ADD_FIELD("bank_name", "s", bankName);
        MYSQL_ADD_FIELD("bank_branch_name", "s", bankBranchName);
        MYSQL_ADD_FIELD("account_name", "s", accountName);
        MYSQL_ADD_FIELD("bank_account", "s", bankAccount);
        MYSQL_ADD_FIELD_NULLABLE("bank_card_front_attachment", "s", bankCardFrontAttachment, true);
        MYSQL_ADD_FIELD("default_flag", "i", defaultFlag);
        MYSQL_ADD_FIELD_NULLABLE("taxpayer_flag", "i", taxpayerFlag, true);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
        MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<DriverBankDO> PtrDriverBankDO;

#endif 
