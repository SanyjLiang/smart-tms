#include "stdafx.h"
#include "CashExpenseService.h"
#include "dao/Plain/cashexpense/CashExpenseDAO.h"
#include "SimpleDateTimeFormat.h"

static constexpr uint64_t kCashCostType = 10;

static constexpr int kCashModuleType = 3;

// Audit status 1 means pending, an edited record must be audited again.
static constexpr int kAuditStatusPending = 1;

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
static CashExpenseDTO::Wrapper toDto(const CarCostCashPayDO& pay)
{
	auto dto = CashExpenseDTO::createShared();
	// Fields whose DO type and DTO type match directly are copied by the macro.
	ZO_STAR_DOMAIN_DO_TO_DTO(dto, pay, amount, Amount, auditStatus, AuditStatus, categoryName, CategoryName, createTime, CreateTime);
	// Numeric ids are stored as uint64_t in the DO and as strings in the DTO.
	dto->cashpayId = toOatpp(std::to_string(pay.getCashPayId()));
	if (pay.getWaybillIdPtr())
		dto->waybillId = toOatpp(std::to_string(pay.getWaybillId()));
	dto->driverId = toOatpp(std::to_string(pay.getDriverId()));
	dto->vehicleId = toOatpp(std::to_string(pay.getVehicleId()));
	dto->costCategoryId = toOatpp(std::to_string(pay.getCategoryId()));
	// Nullable columns must be checked before they are read.
	if (pay.getAttachmentPtr())
		dto->attachment = toOatpp(pay.getAttachment());
	if (pay.getRemarkPtr())
		dto->remark = toOatpp(pay.getRemark());
	dto->moduleType = kCashModuleType;
	dto->moduleId = dto->cashpayId;
	return dto;
}

std::string CashExpenseService::modifyCashPay(const CashExpenseDTO::Wrapper& dto, CashExpenseDTO::Wrapper& out)
{
	if (!dto)
		return "request body is required";

	uint64_t cashPayId = 0;
	if (!parseId(dto->cashpayId, cashPayId))
		return "cashpayId invalidate.";

	CashExpenseDAO dao;
	// No record means no update, report it before writing anything.
	auto res = dao.selectPayById(cashPayId);
	if (!res)
		return "cash pay record not found.";

	// Assemble the DO: only the provided fields are put into the patch.
	CarCostCashPayDO data;
	data.setCashPayId(cashPayId);
	// Set the modify time: the update always changes at least one column.
	data.setUpdateTime(SimpleDateTimeFormat::format());
	// The amount or category may have changed, so the record goes back to pending audit.
	data.setAuditStatus(kAuditStatusPending);
	ZO_STAR_DOMAIN_DTO_TO_DO(data, dto, Amount, amount, Remark, remark, Attachment, attachment);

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
	if (dto->costCategoryId && !dto->costCategoryId->empty())
	{
		if (!parseId(dto->costCategoryId, id))
			return "costCategoryId invalidate.";
		// The category name is not submitted by the client, it is resolved from the category table.
		auto category = dao.selectCategoryById(id, static_cast<int>(kCashCostType));
		if (!category)
			return "cost category not found.";
		data.setCategoryId(category->first);
		data.setCategoryName(category->second);
		data.setCostType(static_cast<int>(kCashCostType));
	}

	// Execute the update: one affected row means the record was updated. Zero rows
	// can also mean the values did not change, so the record is re-read before it
	// is reported as missing.
	if (dao.updatePay(data) != 1 && !dao.selectPayById(cashPayId))
		return "cash pay record not found.";

	auto updated = dao.selectPayById(cashPayId);
	if (!updated)
		return "cash pay record not found.";

	out = toDto(*updated);
	return "";
}
