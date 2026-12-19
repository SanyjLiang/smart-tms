#pragma once

#include <string>

// 文件业务类型
namespace FileBusinessType
{
    // 车辆业务
    inline const std::string VEHICLE = "VEHICLE";
}

// 车辆附件用途编码
namespace VehicleFileUsage
{
    // 行驶证正本
    inline const std::string DRIVING_LICENSE =
        "VEHICLE_DRIVING_LICENSE";

    // 行驶证副本
    inline const std::string DRIVING_LICENSE_COPY =
        "VEHICLE_DRIVING_LICENSE_COPY";

    // 道路运输证
    inline const std::string ROAD_TRANSPORT_CERTIFICATE =
        "VEHICLE_ROAD_TRANSPORT_CERTIFICATE";

    // 挂靠企业协议
    inline const std::string RELY_ENTERPRISE_AGREEMENT =
        "VEHICLE_RELY_ENTERPRISE_AGREEMENT";
}

// 判断文件用途是否属于车辆附件
inline bool isVehicleFileUsage(const std::string& usage)
{
    return usage == VehicleFileUsage::DRIVING_LICENSE ||
        usage == VehicleFileUsage::DRIVING_LICENSE_COPY ||
        usage == VehicleFileUsage::ROAD_TRANSPORT_CERTIFICATE ||
        usage == VehicleFileUsage::RELY_ENTERPRISE_AGREEMENT;
}
