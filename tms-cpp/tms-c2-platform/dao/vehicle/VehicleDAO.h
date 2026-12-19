#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/28

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/

#include "BaseDAO.h"
#include "domain/do/vehicle/DriverVehicleDO.h"
#include "domain/do/vehicle/VehicleDO.h"
#include "domain/do/vehicle/VehicleListRow.h"
#include "domain/query/vehicle/VehicleQuery.h"
#include <list>
#include <string>
#include <vector>

class VehicleDAO : public BaseDAO
{
public:
    // 车辆、创建人及关联行的编号由上层填入。关联行可以为空。
    // 成功返回车辆编号。任一写入失败时回滚整笔新增。
    std::int64_t insertWithDrivers(const VehicleDO& vehicle, const std::vector<PtrDriverVehicleDO>& driverBindings);

    // 按车辆主键和企业 ID 查询一辆未被软删除的车。
    // 查不到时返回空指针，调用方据此返回“车辆不存在或已删除”。
    PtrVehicleDO selectById(
        int64_t vehicleId,
        int64_t enterpriseId);

    // 检查同一企业内有没有其他未删除车辆使用这个车牌。
    // excludeVehicleId 是当前正在修改的车辆，避免把原车牌算成重复。
    bool existsByVehicleNumber(
        const std::string& vehicleNumber,
        int64_t enterpriseId,
        int64_t excludeVehicleId);

    // 只在 DO 字段已经赋值时更新对应列。
    // 不会更新 audit_status、audit_remark、deleted_flag 和创建人字段。
    // 附件字段传 0 时，由 Service 转换成空字符串后写入，表示清空附件。
    // 日期字段由 Service 统一转换为 YYYY-MM-DD HH:mm:ss 后再写入。
    // 返回受影响行数；0 可能表示数据没有变化，也可能表示数据库执行失败。
    int updateVehicle(
        const VehicleDO& data,
        int64_t enterpriseId);

    // Count vehicles that match the list conditions.
    uint64_t count(const VehicleQuery::Wrapper& query , int64_t enterpriseId);

    // Query one page of vehicles with bracket number and driver names.
    std::list<VehicleListRow> selectWithPage(
        const VehicleQuery::Wrapper& query ,
        int64_t enterpriseId);

private:
    std::string buildWhere(
        const VehicleQuery::Wrapper& query ,
        int64_t enterpriseId ,
        SqlParams& params);
};
