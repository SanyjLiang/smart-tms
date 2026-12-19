#pragma once
#ifndef _DRIVER_BANK_MAPPER_
#define _DRIVER_BANK_MAPPER_
#include "Mapper.h"
#include "domain/do/driver/DriverBankDO.h"

// 列顺序必须和 DriverBankDAO 的 SELECT 一致
// 1 bank_id   2 bank_name
class DriverBankMapper : public Mapper<DriverBankDO> {
public:
	DriverBankDO mapper(ResultSet* rs) const override {
		DriverBankDO data;
		data.setBankId(std::to_string(rs->getInt64(1)));
		data.setBankName(rs->isNull(2) ? std::string() : std::string(rs->getString(2)));
		return data;
	}
};
#endif