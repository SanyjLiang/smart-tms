#include "stdafx.h"
#include "OilExpenseService.h"
#include "dao/Plain/oilexpense/OilExpenseDAO.h"
#include "SimpleDateTimeFormat.h"
#include <atomic>
#include <chrono>

// Cost type of the oil expense in t_car_cost_category: 10 cash, 20 oil, 30 ETC, 40 urea.
static constexpr uint64_t kOilCostType = 20;
// Audit status 1 means pending.
static constexpr int kAuditStatusPending = 1;
// The demo deployment owns a single enterprise, so the enterprise id uses a fixed default.
static constexpr uint64_t kDefaultEnterpriseId = 1;
// The request has no fuel type field yet, diesel is used as the default fuel type.
static constexpr uint64_t kDefaultFuelType = 1;
// Creator type of a driver account.
static constexpr int kCreateUserTypeDriver = 1;
static const char* kCreateUserTypeDescDriver = "driver";

// Primary keys of the cost tables are bigint and not auto increment, so they are
// generated in the application layer. SnowFlake of lib-common reads its base from
// the monotonic clock and overflows, a uuid is a string and cannot be stored in a
// bigint column, therefore epoch milliseconds plus a 12 bit sequence is used here.
static uint64_t nextDbId()
{
	static std::atomic<uint64_t> sequence{ 0 };
	const auto now = std::chrono::system_clock::now().time_since_epoch();
	const uint64_t millis = static_cast<uint64_t>(
		std::chrono::duration_cast<std::chrono::milliseconds>(now).count());
	return (millis << 12) | (sequence.fetch_add(1, std::memory_order_relaxed) & 0xFFF);
}

static bool parseId(const oatpp::String& text, uint64_t& id)
{
	if (!text || text->empty())
		return false;
	const char* begin = text->c_str();
	char* end = nullptr;
	errno = 0;
	const unsigned long long value = std::strtoull(begin, &end, 10);
	if (errno != 0 || end == begin || *end != '\0' || value == 0)
		return false;
	id = static_cast<uint64_t>(value);
	return true;
}

static oatpp::String toOatpp(const std::string& text)
{
	return oatpp::String(text.c_str());
}

// Converts one DO record into the response DTO.
static OilExpenseDTO::Wrapper toDto(const CarCostOilPayDO& pay)
{
	auto dto = OilExpenseDTO::createShared();
	// Fields whose DO type and DTO type match directly are copied by the macro.
	ZO_STAR_DOMAIN_DO_TO_DTO(dto, pay, amount, Amount);
	// Numeric ids are stored as uint64_t in the DO and as strings in the DTO.
	dto->oilpayId = toOatpp(std::to_string(pay.getOilPayId()));
	dto->payMode = toOatpp(std::to_string(pay.getPayMode()));
	if (pay.getWaybillIdPtr())
		dto->waybillId = toOatpp(std::to_string(pay.getWaybillId()));
	dto->driverId = toOatpp(std::to_string(pay.getDriverId()));
	dto->vehicleId = toOatpp(std::to_string(pay.getVehicleId()));
	// Nullable columns must be checked before they are read.
	if (pay.getOilCardIdPtr())
		dto->oilCardId = toOatpp(std::to_string(pay.getOilCardId()));
	if (pay.getOilConsumptionPtr())
		dto->oilConsumption = pay.getOilConsumption();
	if (pay.getAttachmentPtr())
		dto->attachment = toOatpp(pay.getAttachment());
	if (pay.getRemarkPtr())
		dto->remark = toOatpp(pay.getRemark());
	return dto;
}

std::string OilExpenseService::addOilPay(const OilExpenseAddDTO::Wrapper& dto, const PayloadDTO& payload, OilExpenseDTO::Wrapper& out)
{
	if (!dto)
		return "request body is required";

	uint64_t driverId = 0;
	if (!parseId(dto->driverId, driverId))
		return "driverId invalidate.";
	uint64_t vehicleId = 0;
	if (!parseId(dto->vehicleId, vehicleId))
		return "vehicleId invalidate.";

	// validate() already guarantees that payMode is '1' or '2'.
	const int payMode = dto->payMode->c_str()[0] - '0';

	OilExpenseDAO dao;
	// The category name is not submitted by the client, it is resolved from the category table.
	auto category = dao.selectCategory(kOilCostType, payMode);
	if (!category)
		return "oil cost category is not configured.";

	// Assemble the DO, the id and the business defaults are set first.
	CarCostOilPayDO data;
	data.setOilPayId(nextDbId());
	data.setEnterpriseId(kDefaultEnterpriseId);
	data.setDriverId(driverId);
	data.setVehicleId(vehicleId);
	data.setFuelType(kDefaultFuelType);
	data.setCategoryId(category->first);
	data.setCategoryName(category->second);
	data.setCostType(static_cast<int>(kOilCostType));
	data.setPayMode(payMode);
	data.setAuditStatus(kAuditStatusPending);
	// The provided fields of the request are copied by the macro.
	ZO_STAR_DOMAIN_DTO_TO_DO(data, dto, Amount, amount, OilConsumption, oilConsumption, Remark, remark, Attachment, attachment);

	uint64_t id = 0;
	if (dto->waybillId && !dto->waybillId->empty())
	{
		if (!parseId(dto->waybillId, id))
			return "waybillId invalidate.";
		data.setWaybillId(id);
	}
	if (dto->oilCardId && !dto->oilCardId->empty())
	{
		if (!parseId(dto->oilCardId, id))
			return "oilCardId invalidate.";
		data.setOilCardId(id);
	}
	// The creator comes from the login payload, 0 means the account id is unknown.
	if (parseId(oatpp::String(payload.getId().c_str()), id))
		data.setCreateUserId(id);
	else
		data.setCreateUserId(0);
	data.setCreateUserName(payload.getUsername());
	data.setCreateUserType(kCreateUserTypeDriver);
	data.setCreateUserTypeDesc(kCreateUserTypeDescDriver);
	// create_time and update_time keep the column default CURRENT_TIMESTAMP.

	// Execute the insert, one affected row means the record was added.
	if (dao.insertPay(data) != 1)
		return "insert oil pay failed.";

	out = toDto(data);
	return "";
}

std::string OilExpenseService::modifyOilPay(const OilExpenseDTO::Wrapper& dto, OilExpenseDTO::Wrapper& out)
{
	if (!dto)
		return "request body is required";

	uint64_t oilPayId = 0;
	if (!parseId(dto->oilpayId, oilPayId))
		return "oilpayId invalidate.";

	OilExpenseDAO dao;
	// No record means no update, report it before writing anything.
	auto res = dao.selectPayById(oilPayId);
	if (!res)
		return "oil pay record not found.";

	// Assemble the DO, only the provided fields are put into the patch.
	CarCostOilPayDO data;
	data.setOilPayId(oilPayId);
	// Set the modify time, the update always changes at least one column.
	data.setUpdateTime(SimpleDateTimeFormat::format());
	// The amount or pay mode may have changed, so the record goes back to pending audit.
	data.setAuditStatus(kAuditStatusPending);
	ZO_STAR_DOMAIN_DTO_TO_DO(data, dto, Amount, amount, OilConsumption, oilConsumption, Remark, remark, Attachment, attachment);

	uint64_t id = 0;
	if (dto->waybillId && !dto->waybillId->empty())
	{
		if (!parseId(dto->waybillId, id))
			return "waybillId invalidate.";
		data.setWaybillId(id);
	}
	if (dto->driverId && !dto->driverId->empty())
	{
		if (!parseId(dto->driverId, id))
			return "driverId invalidate.";
		data.setDriverId(id);
	}
	if (dto->vehicleId && !dto->vehicleId->empty())
	{
		if (!parseId(dto->vehicleId, id))
			return "vehicleId invalidate.";
		data.setVehicleId(id);
	}
	if (dto->oilCardId && !dto->oilCardId->empty())
	{
		if (!parseId(dto->oilCardId, id))
			return "oilCardId invalidate.";
		data.setOilCardId(id);
	}
	if (dto->payMode && !dto->payMode->empty())
	{
		// The pay mode decides the category, so the category follows every pay mode change.
		const int payMode = dto->payMode->c_str()[0] - '0';
		auto category = dao.selectCategory(kOilCostType, payMode);
		if (!category)
			return "oil cost category is not configured.";
		data.setPayMode(payMode);
		data.setCategoryId(category->first);
		data.setCategoryName(category->second);
		data.setCostType(static_cast<int>(kOilCostType));
	}

	// Execute the update, one affected row means the record was updated. Zero rows
	// can also mean the values did not change, so the record is re-read before it
	// is reported as missing.
	if (dao.updatePay(data) != 1 && !dao.selectPayById(oilPayId))
		return "oil pay record not found.";

	auto updated = dao.selectPayById(oilPayId);
	if (!updated)
		return "oil pay record not found.";

	out = toDto(*updated);
	return "";
}
