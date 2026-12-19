#pragma once

#include "Mapper.h"
#include "domain/do/vehicle/VehicleDO.h"

// 车辆主表结果映射器
// 负责把 t_vehicle 的一行数据转换成 VehicleDO，不处理权限和业务校验。
class VehicleMapper : public Mapper<PtrVehicleDO>
{
public:
    // 把一条车辆数据库记录转换为 VehicleDO
    PtrVehicleDO mapper(ResultSet* resultSet) const override;
};
