#pragma once

#ifndef _FLEETBANK_DO_
#define _FLEETBANK_DO_

#include "DoInclude.h"
#include <cstdint>

class FleetBankDO : public BaseDO {
    MYSQL_SYNTHESIZE(uint64_t, bankId, BankId);
    MYSQL_SYNTHESIZE(uint64_t, fleetId, FleetId);
    MYSQL_SYNTHESIZE(std::string, bankType, BankType);
    MYSQL_SYNTHESIZE(std::string, bankName, BankName);
    MYSQL_SYNTHESIZE(std::string, bankBranchName, BankBranchName);
    MYSQL_SYNTHESIZE(std::string, accountName, AccountName);
    MYSQL_SYNTHESIZE(std::string, bankAccount, BankAccount);
    MYSQL_SYNTHESIZE(std::string, attachment, Attachment);
    MYSQL_SYNTHESIZE(int32_t, defaultFlag, DefaultFlag);
    MYSQL_SYNTHESIZE(int32_t, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    FleetBankDO() : BaseDO("t_fleet_bank") {
        MYSQL_ADD_FIELD_PK("bank_id", "ull", bankId);
        MYSQL_ADD_FIELD("fleet_id", "ull", fleetId);
        MYSQL_ADD_FIELD_NULLABLE("bank_type", "s", bankType, true);
        MYSQL_ADD_FIELD("bank_name", "s", bankName);
        MYSQL_ADD_FIELD("bank_branch_name", "s", bankBranchName);
        MYSQL_ADD_FIELD("account_name", "s", accountName);
        MYSQL_ADD_FIELD("bank_account", "s", bankAccount);
        MYSQL_ADD_FIELD_NULLABLE("attachment", "s", attachment, true);
        MYSQL_ADD_FIELD("default_flag", "i", defaultFlag);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<FleetBankDO> PtrFleetBankDO;

#endif // !_FLEETBANK_DO_
