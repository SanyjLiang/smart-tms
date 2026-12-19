#include "stdafx.h"
#include <cstdint>
#include "WaybillFleetDAO.h"

namespace
{
	// Result set mapper for the two columns of the fleet lookup
	class FleetNameMapper : public Mapper<PtrFleetDO>
	{
	public:
		PtrFleetDO mapper(ResultSet* resultSet) const override
		{
			PtrFleetDO fleetDO = std::make_shared<FleetDO>();
			fleetDO->setFleetId(resultSet->getUInt64("fleet_id"));
			fleetDO->setFleetName(resultSet->isNull("fleet_name") ? "" : resultSet->getString("fleet_name"));
			return fleetDO;
		}
	};
}

PtrFleetDO WaybillFleetDAO::selectById(int64_t fleetId)
{
	const std::string sql = "SELECT fleet_id,fleet_name FROM t_fleet WHERE fleet_id=? AND deleted_flag=0";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, fleetId);
	return sqlSession->executeQueryOne<PtrFleetDO>(sql, FleetNameMapper(), params);
}