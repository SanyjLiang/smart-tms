/*
 Copyright Zero One Star. All rights reserved.

 @Author: PiPi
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
#include "WaybillDAO.h"

namespace
{
    class WaybillMapper : public Mapper<PtrWaybillDO>
    {
    public:
        PtrWaybillDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<WaybillDO>();
            data->setWaybillId(rs->getInt64("waybill_id"));
            data->setWaybillNumber(rs->getString("waybill_number"));
            data->setOrderId(rs->getInt64("order_id"));
            data->setShipperId(rs->getInt64("shipper_id"));
            data->setEnterpriseId(rs->getInt64("enterprise_id"));
            data->setOrderType(rs->getInt("order_type"));
            data->setLeadSealNumber(rs->getString("lead_seal_number"));
            data->setContainerNumber(rs->getString("container_number"));
            data->setWaybillStatus(rs->getInt("waybill_status"));
            data->setSubmitReceiveFlag(rs->getInt("submit_receive_flag"));
            data->setDriverId(rs->getInt64("driver_id"));
            data->setVehicleId(rs->getInt64("vehicle_id"));
            data->setFleetId(rs->getInt64("fleet_id"));
            data->setPayableAmount(rs->getDouble("payable_amount"));
            data->setRemark(rs->getString("remark"));
            data->setReceiveGoodsTime(rs->getString("receive_goods_time"));
            data->setLoadTime(rs->getString("load_time"));
            data->setUnloadTime(rs->getString("unload_time"));
            data->setCompleteTime(rs->getString("complete_time"));
            data->setCreateTime(rs->getString("create_time"));
            data->setUpdateTime(rs->getString("update_time"));
            return data;
        }
    };

    class DriverWaybillMapper : public Mapper<WaybillDAO::DriverWaybillRow>
    {
    public:
        WaybillDAO::DriverWaybillRow mapper(ResultSet* rs) const override
        {
            WaybillDAO::DriverWaybillRow data;
            data.waybillId = rs->getInt64("waybill_id");
            data.waybillNumber = rs->getString("waybill_number");
            data.waybillStatus = rs->getInt("waybill_status");
            data.shipperName = rs->getString("shipper_name");
            data.driverName = rs->getString("driver_name");
            data.driverPhone = rs->getString("driver_phone");
            data.vehicleNumber = rs->getString("vehicle_number");
            data.loadAddress = rs->getString("load_address");
            data.unloadAddress = rs->getString("unload_address");
            data.expenseStatus = rs->getInt("expense_status");
            data.createTime = rs->getString("create_time");
            return data;
        }
    };

    std::string buildDriverCondition(const DriverWaybillQuery::Wrapper& query, int64_t driverId, int64_t enterpriseId, SqlParams& params)
    {
        std::string condition = " WHERE w.driver_id=? AND w.enterprise_id=?";
        SQLPARAMS_PUSH(params, "ll", int64_t, driverId);
        SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
        if (query->keyword && !query->keyword->empty())
        {
            condition += " AND (w.waybill_number LIKE CONCAT('%',?,'%') OR o.order_no LIKE CONCAT('%',?,'%') "
                         "OR w.container_number LIKE CONCAT('%',?,'%') OR w.lead_seal_number LIKE CONCAT('%',?,'%'))";
            const auto keyword = query->keyword.getValue({});
            SQLPARAMS_PUSH(params, "s", std::string, keyword);
            SQLPARAMS_PUSH(params, "s", std::string, keyword);
            SQLPARAMS_PUSH(params, "s", std::string, keyword);
            SQLPARAMS_PUSH(params, "s", std::string, keyword);
        }
        if (query->waybillStatus)
        {
            condition += " AND w.waybill_status=?";
            SQLPARAMS_PUSH(params, "i", int, query->waybillStatus.getValue(0));
        }
        if (query->expenseStatus)
        {
            condition += " AND w.pay_status=?";
            SQLPARAMS_PUSH(params, "i", int, query->expenseStatus.getValue(0));
        }
        return condition;
    }

    std::string driverFrom()
    {
        return " FROM t_waybill w "
               "INNER JOIN t_order o ON o.order_id=w.order_id AND o.deleted_flag=0 "
               "INNER JOIN t_shipper s ON s.shipper_id=w.shipper_id AND s.deleted_flag=0 "
               "INNER JOIN t_driver d ON d.driver_id=w.driver_id AND d.deleted_flag=0 "
               "LEFT JOIN t_vehicle v ON v.vehicle_id=w.vehicle_id AND v.deleted_flag=0 ";
    }
}

PtrWaybillDO WaybillDAO::queryById(int64_t waybillId, int64_t enterpriseId)
{
    const std::string sql = "SELECT waybill_id,waybill_number,order_id,shipper_id,enterprise_id,order_type,lead_seal_number,"
                            "container_number,waybill_status,submit_receive_flag,driver_id,vehicle_id,fleet_id,payable_amount,"
                            "remark,receive_goods_time,load_time,unload_time,complete_time,create_time,update_time "
                            "FROM t_waybill WHERE waybill_id=? AND enterprise_id=?";
    return sqlSession->executeQueryOne<PtrWaybillDO>(sql, WaybillMapper(), "%ll%ll", waybillId, enterpriseId);
}

uint64_t WaybillDAO::countByDriver(const DriverWaybillQuery::Wrapper& query, int64_t driverId, int64_t enterpriseId)
{
    SqlParams params;
    return sqlSession->executeQueryNumerical("SELECT COUNT(*)" + driverFrom() + buildDriverCondition(query, driverId, enterpriseId, params), params);
}

std::list<WaybillDAO::DriverWaybillRow> WaybillDAO::selectByDriver(const DriverWaybillQuery::Wrapper& query, int64_t driverId, int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT w.waybill_id,w.waybill_number,w.waybill_status,s.consignor AS shipper_name,d.driver_name,"
                      "d.telephone AS driver_phone,IFNULL(v.vehicle_number,'') AS vehicle_number,"
                      "(SELECT op.address FROM t_order_path op WHERE op.order_id=w.order_id AND op.type=2 ORDER BY op.order_path_id LIMIT 1) AS load_address,"
                      "(SELECT op.address FROM t_order_path op WHERE op.order_id=w.order_id AND op.type=3 ORDER BY op.order_path_id LIMIT 1) AS unload_address,"
                      "w.pay_status AS expense_status,w.create_time"
                      + driverFrom() + buildDriverCondition(query, driverId, enterpriseId, params) +
                      " ORDER BY w.waybill_id DESC";
    sql += " LIMIT " + std::to_string((query->pageIndex.getValue(1) - 1) * query->pageSize.getValue(10)) + "," + std::to_string(query->pageSize.getValue(10));
    return sqlSession->executeQuery<DriverWaybillRow>(sql, DriverWaybillMapper(), params);
}

int WaybillDAO::updateStatus(int64_t waybillId, int64_t driverId, int64_t enterpriseId, int fromStatus, int toStatus)
{
    const std::string sql = "UPDATE t_waybill SET waybill_status=? WHERE waybill_id=? AND driver_id=? AND enterprise_id=? AND waybill_status=?";
    return sqlSession->executeUpdate(sql, "%i%ll%ll%ll%i", toStatus, waybillId, driverId, enterpriseId, fromStatus);
}

int WaybillDAO::completeWaybill(int64_t waybillId, int64_t driverId, int64_t enterpriseId, const std::string& receiveGoodsTime)
{
    const std::string sql = "UPDATE t_waybill SET waybill_status=30,receive_goods_time=?,complete_time=? "
                            "WHERE waybill_id=? AND driver_id=? AND enterprise_id=? AND waybill_status=20";
    return sqlSession->executeUpdate(sql, "%s%s%ll%ll%ll", receiveGoodsTime, receiveGoodsTime, waybillId, driverId, enterpriseId);
}

int WaybillDAO::updateLeadSealNumber(int64_t waybillId, int64_t enterpriseId, const std::string& leadSealNumber)
{
    const std::string sql = "UPDATE t_waybill SET lead_seal_number=? WHERE waybill_id=? AND enterprise_id=?";
    return sqlSession->executeUpdate(sql, "%s%ll%ll", leadSealNumber, waybillId, enterpriseId);
}

int WaybillDAO::updateVoucherTime(int64_t waybillId, int64_t enterpriseId, int type, const std::string& timestamp)
{
    const std::string column = (type == 1 || type == 101) ? "load_time" : "unload_time";
    const std::string sql = "UPDATE t_waybill SET " + column + "=? WHERE waybill_id=? AND enterprise_id=?";
    return sqlSession->executeUpdate(sql, "%s%ll%ll", timestamp, waybillId, enterpriseId);
}