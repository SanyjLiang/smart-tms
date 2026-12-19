#pragma once

#include "service/common/BusinessResult.h"
#include "domain/dto/vehicle/VehicleModifyDTO.h"
#include "domain/dto/vehicle/VehicleDetailDTO.h"
#include "domain/dto/vehicle/VehicleListDTO.h"
#include "domain/query/vehicle/VehicleQuery.h"
#include "domain/dto/PayloadDTO.h"

// 车辆领域服务接口
class VehicleService
{
public:
    VehiclePageDTO::Wrapper queryAll(const VehicleQuery::Wrapper& query, int64_t enterpriseId);
    VehicleDetailDTO::Wrapper getById(int64_t vehicleId, const PayloadDTO& actor);

    // 修改车辆接口
    // 请求覆盖基本信息、行驶证、道路运输证、挂靠信息和车主信息
    // 附件字段只接收文件 ID
    // 当前保留审核状态和审核备注
    OperationResult modifyVehicle(
        const VehicleModifyDTO::Wrapper& dto,
        const PayloadDTO& payload);
};
