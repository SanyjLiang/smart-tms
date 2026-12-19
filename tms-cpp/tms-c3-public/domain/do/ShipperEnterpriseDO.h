#pragma once

#include "DoInclude.h"
#include <cstdint>

class ShipperEnterpriseDO : public BaseDO
{
	MYSQL_SYNTHESIZE(uint64_t, id, Id);
	MYSQL_SYNTHESIZE(uint64_t, shipperId, ShipperId);
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
	ShipperEnterpriseDO() : BaseDO("t_shipper_enterprise")
	{
		MYSQL_ADD_FIELD_PK("id", "ull", id);
		MYSQL_ADD_FIELD("shipper_id", "ull", shipperId);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<ShipperEnterpriseDO> PtrShipperEnterpriseDO;
