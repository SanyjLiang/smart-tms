/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/12/02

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
#include "dao/selection/SelectionSql.h"
#include <limits>

namespace {
using namespace selection_sql;

SqlParams waybillParams(std::uint64_t enterpriseId, std::uint64_t waybillId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, waybillId);
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, enterpriseId);
    return params;
}

void appendNullable(SqlParams& params, const std::optional<std::string>& value)
{
    if (value) {
        SQLPARAMS_PUSH(params, "s", std::string, *value);
    } else {
        SQLPARAMS_PUSH(params, "nul", int, sql::DataType::SQLNULL);
    }
}

SqlParams voucherParams(const WaybillCargoData& data)
{
    SqlParams params;
    for (auto field : {&data.location, &data.longitude, &data.latitude, &data.attachment,
            &data.sceneAttachment, &data.poundListAttachment, &data.adcode}) {
        appendNullable(params, *field);
    }
    return params;
}

std::optional<std::string> readText(sql::ResultSet& row, const char* column)
{
    if (row.isNull(column)) return {};
    return row.getString(column).asStdString();
}
}

PtrWaybillDO WaybillDAO::lockWaybill(std::uint64_t enterpriseId, std::uint64_t waybillId)
{
    auto stmt = prepare(sqlSession,
        "SELECT waybill_id, driver_id, waybill_status, load_time, unload_time, lead_seal_number "
        "FROM t_waybill WHERE waybill_id=? AND enterprise_id=? FOR UPDATE",
        waybillParams(enterpriseId, waybillId));
    std::unique_ptr<sql::ResultSet> row(stmt->executeQuery());
    if (!row->next()) return {};
    auto result = std::make_shared<WaybillDO>();
    result->setWaybillId(row->getUInt64("waybill_id"));
    result->setDriverId(row->getUInt64("driver_id"));
    result->setWaybillStatus(row->getInt("waybill_status"));
    result->setLoadTime(row->getString("load_time").asStdString());
    if (!row->isNull("unload_time")) result->setUnloadTime(row->getString("unload_time").asStdString());
    if (auto seal = readText(*row, "lead_seal_number")) result->setLeadSealNumber(*seal);
    return result;
}

std::optional<WaybillDetailData> WaybillDAO::selectDetail(std::uint64_t enterpriseId, std::uint64_t waybillId)
{
    auto stmt = prepare(sqlSession,
        "SELECT w.waybill_id,w.waybill_number,w.waybill_status,w.driver_id,w.shipper_id,"
        "w.route_name,w.lead_seal_number,d.driver_name,v.vehicle_number "
        "FROM t_waybill w LEFT JOIN t_driver d ON d.driver_id=w.driver_id AND d.enterprise_id=w.enterprise_id "
        "LEFT JOIN t_vehicle v ON v.vehicle_id=w.vehicle_id AND v.enterprise_id=w.enterprise_id "
        "WHERE w.waybill_id=? AND w.enterprise_id=?", waybillParams(enterpriseId, waybillId));
    std::unique_ptr<sql::ResultSet> row(stmt->executeQuery());
    if (!row->next()) return {};
    WaybillDetailData result;
    result.waybill = std::make_shared<WaybillDO>();
    auto& data = *result.waybill;
    data.setWaybillId(row->getUInt64("waybill_id"));
    data.setWaybillNumber(row->getString("waybill_number").asStdString());
    data.setWaybillStatus(row->getInt("waybill_status"));
    data.setDriverId(row->getUInt64("driver_id"));
    data.setShipperId(row->getUInt64("shipper_id"));
    if (auto route = readText(*row, "route_name")) data.setRouteName(*route);
    if (auto seal = readText(*row, "lead_seal_number")) data.setLeadSealNumber(*seal);
    result.driverName = readText(*row, "driver_name");
    result.vehicleNumber = readText(*row, "vehicle_number");
    return result;
}

std::optional<WaybillVoucherSnapshot> WaybillDAO::selectVoucher(std::uint64_t voucherId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, voucherId);
    auto stmt = prepare(sqlSession,
        "SELECT location, longitude, latitude, attachment, scene_attachment, pound_list_attachment "
        "FROM t_waybill_voucher WHERE waybill_voucher_id=?",
        params);
    std::unique_ptr<sql::ResultSet> row(stmt->executeQuery());
    if (!row->next()) return {};
    WaybillVoucherSnapshot result;
    result.location = readText(*row, "location");
    result.longitude = readText(*row, "longitude");
    result.latitude = readText(*row, "latitude");
    result.attachment = readText(*row, "attachment");
    result.sceneAttachment = readText(*row, "scene_attachment");
    result.poundListAttachment = readText(*row, "pound_list_attachment");
    return result;
}

std::optional<std::uint64_t> WaybillDAO::selectVoucherId(std::uint64_t waybillId, std::int32_t type)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, waybillId);
    SQLPARAMS_PUSH(params, "i", std::int32_t, type);
    auto stmt = prepare(sqlSession,
        "SELECT waybill_voucher_id FROM t_waybill_voucher WHERE waybill_id=? AND type=? FOR UPDATE", params);
    std::unique_ptr<sql::ResultSet> row(stmt->executeQuery());
    if (!row->next()) return {};
    return row->getUInt64(1);
}

std::uint64_t WaybillDAO::allocateVoucherId()
{
    const auto id = count(sqlSession, "SELECT UUID_SHORT()", {});
    if (id == 0 || id > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)())) {
        throw std::runtime_error("Voucher ID unavailable");
    }
    return id;
}

void WaybillDAO::insertVoucher(std::uint64_t voucherId, const WaybillCargoData& data,
    std::uint64_t operatorId, const std::string& operatorName, std::int32_t userType,
    const std::string& userTypeDesc)
{
    auto params = voucherParams(data);
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, voucherId);
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, data.waybillId);
    SQLPARAMS_PUSH(params, "i", std::int32_t, data.type);
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, operatorId);
    SQLPARAMS_PUSH(params, "s", std::string, operatorName);
    SQLPARAMS_PUSH(params, "i", std::int32_t, userType);
    SQLPARAMS_PUSH(params, "s", std::string, userTypeDesc);
    if (selection_sql::update(sqlSession,
        "INSERT INTO t_waybill_voucher (location,longitude,latitude,attachment,scene_attachment,"
        "pound_list_attachment,adcode,waybill_voucher_id,waybill_id,type,create_user_id,"
        "create_user_name,create_user_type,create_user_type_desc) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        params) != 1) throw std::runtime_error("Voucher insert failed");
}

void WaybillDAO::updateVoucher(std::uint64_t voucherId, const WaybillCargoData& data)
{
    auto params = voucherParams(data);
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, voucherId);
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, data.waybillId);
    SQLPARAMS_PUSH(params, "i", std::int32_t, data.type);
    selection_sql::update(sqlSession,
        "UPDATE t_waybill_voucher SET location=COALESCE(?,location),longitude=COALESCE(?,longitude),"
        "latitude=COALESCE(?,latitude),attachment=COALESCE(?,attachment),"
        "scene_attachment=COALESCE(?,scene_attachment),pound_list_attachment=COALESCE(?,pound_list_attachment),"
        "adcode=COALESCE(?,adcode) WHERE waybill_voucher_id=? AND waybill_id=? AND type=?", params);
}

void WaybillDAO::updateCargo(std::uint64_t enterpriseId, const WaybillCargoData& data)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, data.operateTime);
    appendNullable(params, data.poundListQuantity);
    const auto filter = waybillParams(enterpriseId, data.waybillId);
    params.insert(params.end(), filter.begin(), filter.end());
    const char* query = data.type == 1 ?
        "UPDATE t_waybill SET load_time=?,load_pound_list_quantity=COALESCE(?,load_pound_list_quantity) WHERE waybill_id=? AND enterprise_id=?" :
        "UPDATE t_waybill SET unload_time=?,unload_pound_list_quantity=COALESCE(?,unload_pound_list_quantity) WHERE waybill_id=? AND enterprise_id=?";
    selection_sql::update(sqlSession, query, params);
}

void WaybillDAO::updateSeal(std::uint64_t enterpriseId, std::uint64_t waybillId,
    const std::string& seal, const std::string& updateTime)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, seal);
    SQLPARAMS_PUSH(params, "s", std::string, updateTime);
    const auto filter = waybillParams(enterpriseId, waybillId);
    params.insert(params.end(), filter.begin(), filter.end());
    selection_sql::update(sqlSession,
        "UPDATE t_waybill SET lead_seal_number=?, update_time=? WHERE waybill_id=? AND enterprise_id=?", params);
}
