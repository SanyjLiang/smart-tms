/*
 Copyright Zero One Star. All rights reserved.

 @Author: Youmingbigan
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
#include "stdafx.h"
#include "OrderDAO.h"

namespace
{
    class WaybillDetailMapper : public Mapper<std::shared_ptr<OrderDAO::WaybillDetailRow>>
    {
    public:
        std::shared_ptr<OrderDAO::WaybillDetailRow> mapper(ResultSet* rs) const override
        {
            auto row = std::make_shared<OrderDAO::WaybillDetailRow>();
            row->waybillId = rs->getUInt64("waybill_id");
            row->waybillNumber = rs->getString("waybill_number");
            row->waybillStatus = rs->getInt("waybill_status");
            row->routeName = rs->getString("route_name");
            row->leadSealNumber = rs->getString("lead_seal_number");
            row->driverId = rs->getUInt64("driver_id");
            row->driverName = rs->getString("driver_name");
            row->vehicleNumber = rs->getString("vehicle_number");
            return row;
        }
    };

    class OrderMapper : public Mapper<PtrOrderDO>
    {
    public:
        PtrOrderDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<OrderDO>();
            data->setOrderId(rs->getInt64("order_id"));
            data->setOrderNo(rs->getString("order_no"));
            data->setShipperId(rs->getInt64("shipper_id"));
            data->setEnterpriseId(rs->getInt64("enterprise_id"));
            data->setOrderType(rs->getInt("order_type"));
            data->setContainerBusinessTypeId(rs->getInt64("container_business_type_id"));
            data->setCabinetId(rs->getInt64("cabinet_id"));
            data->setStatus(rs->getInt("status"));
            data->setLoadTime(rs->getString("load_time"));
            data->setUnloadTime(rs->getString("unload_time"));
            data->setRemark(rs->getString("remark"));
            data->setDeletedFlag(rs->getBoolean("deleted_flag"));
            return data;
        }
    };
}

PtrOrderDO OrderDAO::queryById(int64_t orderId, int64_t enterpriseId)
{
    const std::string sql = "SELECT order_id,order_no,shipper_id,enterprise_id,order_type,container_business_type_id,"
                            "cabinet_id,status,load_time,unload_time,remark,deleted_flag "
                            "FROM t_order WHERE order_id=? AND enterprise_id=? AND deleted_flag=0";
    return sqlSession->executeQueryOne<PtrOrderDO>(sql, OrderMapper(), "%ll%ll", orderId, enterpriseId);
}

PtrOrderDO OrderDAO::queryByOrderNo(const std::string& orderNo, int64_t enterpriseId)
{
    const std::string sql = "SELECT order_id,order_no,shipper_id,enterprise_id,order_type,container_business_type_id,"
                            "cabinet_id,status,load_time,unload_time,remark,deleted_flag "
                            "FROM t_order WHERE order_no=? AND enterprise_id=? AND deleted_flag=0 LIMIT 1";
    return sqlSession->executeQueryOne<PtrOrderDO>(sql, OrderMapper(), "%s%ll", orderNo, enterpriseId);
}

std::shared_ptr<OrderDAO::WaybillDetailRow> OrderDAO::queryWaybillDetail(uint64_t waybillId, int64_t enterpriseId)
{
    const std::string sql =
        "SELECT w.waybill_id, w.waybill_number, w.waybill_status, w.driver_id, "
        "IFNULL(w.route_name, '') AS route_name, IFNULL(w.lead_seal_number, '') AS lead_seal_number, "
        "IFNULL(d.driver_name, '') AS driver_name, IFNULL(v.vehicle_number, '') AS vehicle_number "
        "FROM t_waybill w "
        "LEFT JOIN t_driver d ON d.driver_id=w.driver_id AND d.enterprise_id=w.enterprise_id AND d.deleted_flag=0 "
        "LEFT JOIN t_vehicle v ON v.vehicle_id=w.vehicle_id AND v.enterprise_id=w.enterprise_id AND v.deleted_flag=0 "
        "WHERE w.waybill_id=? AND w.enterprise_id=?";
    return sqlSession->executeQueryOne<std::shared_ptr<WaybillDetailRow>>(
        sql, WaybillDetailMapper(), "%ull%ll", waybillId, enterpriseId);
}
