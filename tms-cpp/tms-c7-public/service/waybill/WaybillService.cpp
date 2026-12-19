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
#include "WaybillService.h"
#include "service/waybill/LoadUnloadDetailService.h"
#include "service/waybill/LoadUnloadRecordListService.h"
#include "ScopedSqlTransaction.h"
#include "SimpleDateTimeFormat.h"
#include "Message.h"
#include <charconv>
#include <iomanip>
#include <locale>
#include <sstream>

namespace {
constexpr int EMPLOYEE_USER_TYPE = 1;
constexpr int DRIVER_USER_TYPE = 2;
constexpr int SHIPPER_USER_TYPE = 3;
constexpr int TRANSPORTING_STATUS = 20;

std::optional<std::uint64_t> actorId(const PayloadDTO& actor)
{
    if (actor.getEnterpriseId() <= 0) return {};
    const auto text = actor.getId();
    std::uint64_t id = 0;
    const auto parsed = std::from_chars(text.data(), text.data() + text.size(), id);
    if (parsed.ec != std::errc{} || parsed.ptr != text.data() + text.size() || id == 0) return {};
    return id;
}

bool canWrite(const PayloadDTO& actor, std::uint64_t id, const WaybillDO& row)
{
    return actor.getUserType() == EMPLOYEE_USER_TYPE ||
        (actor.getUserType() == DRIVER_USER_TYPE && row.getDriverId() == id);
}

bool canRead(const PayloadDTO& actor, std::uint64_t id, const WaybillDO& row)
{
    return canWrite(actor, id, row) ||
        (actor.getUserType() == SHIPPER_USER_TYPE && row.getShipperId() == id);
}

std::optional<std::string> optionalText(const oatpp::String& value, bool decimal = false)
{
    if (!value || (decimal && value->empty())) return {};
    return *value;
}

// 将浮点磅单重量格式化为保留三位小数的字符串，兼容原表 decimal 字符串字段
std::optional<std::string> optionalWeight(const oatpp::Float64& value)
{
    if (!value) return {};
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << std::fixed << std::setprecision(3) << *value;
    return out.str();
}

WaybillCargoData toData(const WaybillCargoDTO& dto)
{
    return {static_cast<std::uint64_t>(*dto.waybillId), *dto.type, *dto.operateTime,
        optionalText(dto.location), optionalText(dto.longitude, true), optionalText(dto.latitude, true),
        optionalText(dto.attachment), optionalText(dto.sceneAttachment), optionalText(dto.poundListAttachment),
        optionalWeight(dto.poundWeight), std::nullopt};
}

bool validCargoOrder(const WaybillDO& row, const WaybillCargoData& data)
{
    if (data.type == 1)
        return !row.getUnloadTimePtr() || data.operateTime <= row.getUnloadTime();
    return data.operateTime >= row.getLoadTime();
}
}

WaybillCargoResult WaybillService::addCargo(const WaybillCargoDTO& cargo, const PayloadDTO& actor)
{
    return saveCargo(cargo, actor, {});
}

WaybillCargoResult WaybillService::modifyCargo(const WaybillCargoEditDTO& cargo, const PayloadDTO& actor)
{
    if (!cargo.voucherId || cargo.voucherId <= 0) return {RS_PARAMS_INVALID, {}};
    return saveCargo(cargo, actor, static_cast<std::uint64_t>(*cargo.voucherId));
}

WaybillCargoResult WaybillService::saveCargo(const WaybillCargoDTO& cargo, const PayloadDTO& actor,
    std::optional<std::uint64_t> voucherId)
{
    const auto id = actorId(actor);
    if (!id || (actor.getUserType() != EMPLOYEE_USER_TYPE && actor.getUserType() != DRIVER_USER_TYPE)) return {RS_FORBIDDEN, {}};
    if (!cargo.waybillId || cargo.waybillId <= 0 || !cargo.type ||
        (cargo.type != 1 && cargo.type != 2) || !cargo.attachment || cargo.attachment->empty() ||
        !cargo.operateTime || cargo.operateTime->empty())
        return {RS_PARAMS_INVALID, {}};
    const auto data = toData(cargo);
    const auto enterpriseId = static_cast<std::uint64_t>(actor.getEnterpriseId());

    WaybillDAO dao;
    ScopedSqlTransaction transaction(dao.getSqlSession());
    const auto row = dao.lockWaybill(enterpriseId, data.waybillId);
    if (!row) return {ResultStatus("Waybill not found", 9999), {}};
    if (!canWrite(actor, *id, *row)) return {RS_FORBIDDEN, {}};
    if (row->getWaybillStatus() != TRANSPORTING_STATUS) return {ResultStatus("Waybill is not in transport", 9999), {}};
    if (!validCargoOrder(*row, data)) return {ResultStatus("Invalid loading/unloading time order", 9995), {}};

    const auto existing = dao.selectVoucherId(data.waybillId, data.type);
    std::uint64_t savedVoucherId = 0;
    if (voucherId) {
        if (!existing || *voucherId != *existing) return {ResultStatus("Voucher does not match waybill and type", 9999), {}};
        savedVoucherId = *voucherId;
        dao.updateVoucher(savedVoucherId, data);
    } else {
        if (existing) return {ResultStatus("Voucher already exists; modify the existing record", 9999), {}};
        const auto name = actor.getUsername();
        const auto description = actor.getUserTypeDesc();
        if (name.empty() || description.empty()) return {RS_FORBIDDEN, {}};
        savedVoucherId = dao.allocateVoucherId();
        dao.insertVoucher(savedVoucherId, data, *id, name, actor.getUserType(), description);
    }
    dao.updateCargo(enterpriseId, data);
    const auto snapshot = dao.selectVoucher(savedVoucherId);
    transaction.commit();

    auto detail = LoadUnloadDetailDTO::createShared();
    detail->voucherId = static_cast<v_uint64>(savedVoucherId);
    detail->waybillId = static_cast<v_uint64>(data.waybillId);
    detail->type = data.type;
    detail->location = snapshot ? snapshot->location.value_or("") : data.location.value_or("");
    detail->longitude = snapshot ? snapshot->longitude.value_or("") : data.longitude.value_or("");
    detail->latitude = snapshot ? snapshot->latitude.value_or("") : data.latitude.value_or("");
    detail->attachment = snapshot ? snapshot->attachment.value_or("") : data.attachment.value_or("");
    detail->sceneAttachment = snapshot ? snapshot->sceneAttachment.value_or("") : data.sceneAttachment.value_or("");
    detail->poundListAttachment = snapshot ? snapshot->poundListAttachment.value_or("") : data.poundListAttachment.value_or("");
    detail->poundWeight = cargo.poundWeight;
    detail->operateTime = data.operateTime;
    return {RS_SUCCESS, detail};
}

WaybillSealResult WaybillService::modifySeal(const WaybillSealEditDTO& seal, const PayloadDTO& actor)
{
    const auto id = actorId(actor);
    if (!id || (actor.getUserType() != EMPLOYEE_USER_TYPE && actor.getUserType() != DRIVER_USER_TYPE)) return {RS_FORBIDDEN, {}};
    if (!seal.waybillId || seal.waybillId <= 0 || !seal.leadSealNumber || seal.leadSealNumber->empty())
        return {RS_PARAMS_INVALID, {}};
    const auto enterpriseId = static_cast<std::uint64_t>(actor.getEnterpriseId());
    const auto waybillId = static_cast<std::uint64_t>(*seal.waybillId);

    WaybillDAO dao;
    ScopedSqlTransaction transaction(dao.getSqlSession());
    const auto row = dao.lockWaybill(enterpriseId, waybillId);
    if (!row) return {ResultStatus("Waybill not found", 9999), {}};
    if (!canWrite(actor, *id, *row)) return {RS_FORBIDDEN, {}};
    if (row->getWaybillStatus() != TRANSPORTING_STATUS) return {ResultStatus("Waybill is not in transport", 9999), {}};
    // 若客户端传入原铅封号，则执行乐观锁校验，防止覆盖并发修改
    if (seal.previousLeadSealNumber && !seal.previousLeadSealNumber->empty()) {
        const std::string currentSeal = row->getLeadSealNumberPtr() ? row->getLeadSealNumber() : std::string();
        if (*seal.previousLeadSealNumber != currentSeal) {
            return {ResultStatus("Lead seal number has been changed, please refresh the waybill", 9999), {}};
        }
    }
    const std::string now = SimpleDateTimeFormat::format();
    dao.updateSeal(enterpriseId, waybillId, *seal.leadSealNumber, now);
    transaction.commit();

    auto vo = ModifyLeadSealVO::createShared();
    vo->waybillId = static_cast<v_uint64>(waybillId);
    vo->leadSealNumber = *seal.leadSealNumber;
    vo->updateTime = now;
    return {RS_SUCCESS, vo};
}

WaybillDetailResult WaybillService::queryDetail(v_int64 waybillId, const PayloadDTO& actor)
{
    const auto id = actorId(actor);
    if (!id || (actor.getUserType() != EMPLOYEE_USER_TYPE && actor.getUserType() != DRIVER_USER_TYPE && actor.getUserType() != SHIPPER_USER_TYPE))
        return {RS_FORBIDDEN, {}};
    if (waybillId <= 0) return {RS_PARAMS_INVALID, {}};
    WaybillDAO dao;
    const auto data = dao.selectDetail(static_cast<std::uint64_t>(actor.getEnterpriseId()),
        static_cast<std::uint64_t>(waybillId));
    if (!data) return {ResultStatus("Waybill not found", 9999), {}};
    const auto& row = *data->waybill;
    if (!canRead(actor, *id, row)) return {RS_FORBIDDEN, {}};

    auto dto = WaybillDetailDTO::createShared();
    dto->waybillId = static_cast<v_int64>(row.getWaybillId());
    dto->waybillNumber = row.getWaybillNumber();
    dto->waybillStatus = row.getWaybillStatus();
    if (row.getRouteNamePtr()) dto->routeName = row.getRouteName();
    if (row.getLeadSealNumberPtr()) dto->leadSealNumber = row.getLeadSealNumber();
    if (data->driverName) dto->driverName = *data->driverName;
    if (data->vehicleNumber) dto->vehicleNumber = *data->vehicleNumber;
    return {RS_SUCCESS, dto};
}

LoadUnloadDetailDTO::Wrapper WaybillService::queryLoadUnloadDetail(
	const LoadUnloadDetailQuery::Wrapper& query)
{
	LoadUnloadDetailService service;
	return service.queryLoadUnloadDetail(query);
}

LoadUnloadRecordListDTO::Wrapper WaybillService::queryLoadUnloadRecordList(
	const LoadUnloadRecordListQuery::Wrapper& query)
{
	LoadUnloadRecordListService service;
	return service.queryLoadUnloadRecordList(query);
}
