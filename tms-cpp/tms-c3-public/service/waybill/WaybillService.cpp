/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/27 20:15:00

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
#include "../../dao/waybill/WaybillDAO.h"
#include "../../dao/waybill/WaybillVoucherDAO.h"
#include "../../dao/waybill/WaybillGoodsDAO.h"
#include "../../dao/waybill/WaybillPathDAO.h"
#include "../../dao/waybill/DriverDAO.h"
#include "../../dao/waybill/OrderNumberDAO.h"
#include "../../dao/data_selection/VehicleDAO.h"
#include "../../dao/waybill/WaybillFleetDAO.h"
#include "SimpleDateTimeFormat.h"
#include "id/SnowFlake.h"

#include <exception>
#include <string>

namespace
{
	// Boundary values of the paging parameters
	const uint64_t MIN_PAGE_INDEX = 1;
	const uint64_t DEFAULT_PAGE_SIZE = 10;
	const uint64_t MAX_PAGE_SIZE = 100;

	// Waybill status values which close the waybill
	const int WAYBILL_STATUS_FINISHED = 30;
	const int WAYBILL_STATUS_CANCELED = 50;

	// Goods units used by the prototype
	const int32_t GOODS_UNIT_TON = 1;
	const int32_t GOODS_UNIT_PIECE = 2;
	const int32_t GOODS_UNIT_CUBIC = 3;

	// The waybill detail only previews the newest vouchers, the full list has its own paging interface
	const uint64_t MAX_VOUCHER_PREVIEW_SIZE = 20;

	// Voucher types accepted by the add interface
	const int32_t VOUCHER_TYPE_LOADING = 1;
	const int32_t VOUCHER_TYPE_UNLOADING = 2;
	const int32_t VOUCHER_TYPE_CONTAINER_LOADING = 101;
	const int32_t VOUCHER_TYPE_CONTAINER_UNLOADING = 102;

	// Convert the decimal text read from the database into a double value
	double toDouble(const std::string& text)
	{
		if (text.empty())
		{
			return 0.0;
		}
		try
		{
			return std::stod(text);
		}
		catch (...)
		{
			return 0.0;
		}
	}

	// Count the file keys stored in a comma separated attachment column,
	// empty items are ignored so that trailing separators are harmless
	int32_t countAttachmentKeys(const std::string& keys)
	{
		int32_t count = 0;
		std::string::size_type begin = 0;
		while (begin < keys.size())
		{
			auto end = keys.find(',', begin);
			if (end == std::string::npos)
			{
				end = keys.size();
			}
			// Blank items are ignored, only a real file key is counted
			auto first = keys.find_first_not_of(" \t\r\n", begin);
			bool hasContent = first != std::string::npos && first < end;
			if (hasContent)
			{
				count++;
			}
			begin = end + 1;
		}
		return count;
	}

	// Voucher type: 1 loading, 2 unloading, 101 loading container, 102 unloading container
	std::string voucherTypeName(int32_t type)
	{
		switch (type)
		{
		case 1:
			return "loading";
		case 2:
			return "unloading";
		case 101:
			return "loading container";
		case 102:
			return "unloading container";
		default:
			return "";
		}
	}

	// A closed waybill (finished or canceled) can not be edited any more
	bool isVoucherEditable(int waybillStatus)
	{
		return waybillStatus != WAYBILL_STATUS_FINISHED && waybillStatus != WAYBILL_STATUS_CANCELED;
	}

	// Check whether the submitted voucher type is supported
	bool isValidVoucherType(int32_t type)
	{
		return type == VOUCHER_TYPE_LOADING
			|| type == VOUCHER_TYPE_UNLOADING
			|| type == VOUCHER_TYPE_CONTAINER_LOADING
			|| type == VOUCHER_TYPE_CONTAINER_UNLOADING;
	}

	// Check whether an optional text field really carries a value
	bool hasText(const oatpp::String& value)
	{
		return value && !value->empty();
	}

	// Check that the waybill exists and is not canceled
	int64_t checkWaybillEditable(WaybillDAO& dao, uint64_t waybillId)
	{
		if (dao.countByWaybillId(waybillId) == 0)
			return WAYBILL_RESULT_NOT_FOUND;
		if (dao.countEditableByWaybillId(waybillId) == 0)
			return WAYBILL_RESULT_LOCKED;
		return WAYBILL_RESULT_OK;
	}

	// Text name of the waybill status, the Chinese wording comes from the database comment
	std::string waybillStatusName(int32_t status)
	{
		switch (status)
		{
		case 10:
			return ZH_WORDS_GETTER("waybill.status.waiting");
		case 20:
			return ZH_WORDS_GETTER("waybill.status.transporting");
		case 30:
			return ZH_WORDS_GETTER("waybill.status.finished");
		case 50:
			return ZH_WORDS_GETTER("waybill.status.canceled");
		default:
			return "";
		}
	}

	// Text name of the order type of a waybill, the column is t_waybill.order_type
	std::string orderTypeName(int32_t orderType)
	{
		switch (orderType)
		{
		case 1:
			return ZH_WORDS_GETTER("waybill.order-type.normal");
		case 2:
			return ZH_WORDS_GETTER("waybill.order-type.network");
		case 3:
			return ZH_WORDS_GETTER("waybill.order-type.anlian");
		default:
			return "";
		}
	}

	// Text name of the goods unit, the column is t_waybill_goods.goods_unit
	std::string goodsUnitName(int32_t goodsUnit)
	{
		switch (goodsUnit)
		{
		case GOODS_UNIT_TON:
			return ZH_WORDS_GETTER("waybill.goods-unit.ton");
		case GOODS_UNIT_PIECE:
			return ZH_WORDS_GETTER("waybill.goods-unit.piece");
		case GOODS_UNIT_CUBIC:
			return ZH_WORDS_GETTER("waybill.goods-unit.cubic");
		default:
			return "";
		}
	}

	// Query the driver name, the driver is optional for a waybill
	void fillDriver(WaybillDetailDTO::Wrapper& vo, int64_t driverId)
	{
		vo->driverName = "";
		if (driverId <= 0)
		{
			return;
		}
		DriverDAO driverDAO;
		const PtrDriverDO driver = driverDAO.selectNameAndTelephoneById(driverId);
		if (driver)
		{
			vo->driverName = driver->getDriverName();
		}
	}

	// Query the plate number, the vehicle is optional for a waybill
	void fillVehicle(WaybillDetailDTO::Wrapper& vo, int64_t vehicleId)
	{
		vo->vehicleNumber = "";
		if (vehicleId <= 0)
		{
			return;
		}
		VehicleDAO vehicleDAO;
		const PtrVehicleDO vehicle = vehicleDAO.selectById(vehicleId);
		if (vehicle)
		{
			vo->vehicleNumber = vehicle->getVehicleNumber();
		}
	}
}

LoadUnloadRecordListDTO::Wrapper WaybillService::queryLoadUnloadRecordList(
	const LoadUnloadRecordListQuery::Wrapper& query)
{
	auto data = LoadUnloadRecordListDTO::createShared();

	// The waybill id is required
	if (!query || !query->waybillId || query->waybillId.getValue(0) == 0)
	{
		return nullptr;
	}

	const uint64_t waybillId = query->waybillId.getValue(0);

	// The voucher list belongs to one waybill, a missing waybill is reported back as null
	WaybillDAO waybillDao;
	if (!waybillDao.selectStatusById(waybillId))
	{
		return nullptr;
	}

	// The voucher type filter is optional
	const bool filterType = query->type != nullptr;
	const int32_t type = filterType ? query->type.getValue(0) : 0;

	// Convert every database entity into a record item
	WaybillVoucherDAO voucherDao;
	for (WaybillVoucherDO& row : voucherDao.selectByWaybillId(waybillId, filterType, type))
	{
		auto item = LoadUnloadRecordListItemDTO::createShared();
		item->voucherId = row.getWaybillVoucherId();
		item->type = row.getType();
		item->location = row.getLocation();
		item->operateTime = row.getCreateTime();
		data->rows->push_back(item);
	}

	return data;
}

int64_t WaybillService::addVoucher(const AddLoadUnloadDTO::Wrapper& dto)
{
	// 1. Business parameter validation, the c8 contract marks attachment and
	// operateTime as required fields
	if (!dto || !dto->waybillId || !dto->type || !hasText(dto->attachment) || !hasText(dto->operateTime))
		return WAYBILL_RESULT_PARAM_INVALID;

	const int64_t waybillId = dto->waybillId.getValue(0);
	const int32_t type = dto->type.getValue(0);
	if (waybillId <= 0 || !isValidVoucherType(type))
		return WAYBILL_RESULT_PARAM_INVALID;

	try
	{
		// 2. The waybill must exist and must not be canceled
		WaybillDAO waybillDAO;
		const int64_t state = checkWaybillEditable(waybillDAO, waybillId);
		if (state != WAYBILL_RESULT_OK)
			return state;

		// 3. The unique index uk_type_waybill allows one voucher per waybill and type
		WaybillVoucherDAO voucherDAO;
		if (voucherDAO.countByWaybillIdAndType(waybillId, type) > 0)
			return WAYBILL_RESULT_DUPLICATED;

		// 4. Domain model conversion: DTO -> DO
		WaybillVoucherDO data;
		data.setWaybillVoucherId(SnowFlake::getInstance()->nextId());
		data.setWaybillId(waybillId);
		data.setType(type);
		if (dto->attachment) data.setAttachment(dto->attachment.getValue(""));
		if (dto->sceneAttachment) data.setSceneAttachment(dto->sceneAttachment.getValue(""));
		if (dto->poundListAttachment) data.setPoundListAttachment(dto->poundListAttachment.getValue(""));
		if (dto->location) data.setLocation(dto->location.getValue(""));
		if (dto->longitude) data.setLongitude(dto->longitude.getValue(""));
		if (dto->latitude) data.setLatitude(dto->latitude.getValue(""));

		// 5. Columns which are NOT NULL in the table but absent from the request
		data.setCreateUserId(0);
		data.setCreateUserName("system");
		data.setCreateUserType(0);
		data.setCreateUserTypeDesc("system");
		data.setCreateTime(dto->operateTime.getValue(""));

		// 6. Persist the voucher row and return the new primary key
		if (voucherDAO.insertVoucher(data) <= 0)
			return WAYBILL_RESULT_DB_FAILED;

		// 7. The pound weight and the operation time belong to the waybill row
		waybillDAO.updateLoadUnloadInfo(waybillId, type,
			dto->operateTime.getValue(""),
			dto->poundWeight ? dto->poundWeight.getValue(0.0) : 0.0);

		return static_cast<int64_t>(data.getWaybillVoucherId());
	}
	catch (const std::exception&)
	{
		// Database errors must not leak to the framework as HTTP 500
		return WAYBILL_RESULT_DB_FAILED;
	}
}

WaybillDetailDTO::Wrapper WaybillService::queryWaybillDetail(uint64_t waybillId, const PayloadDTO& payload)
{
	// The waybill id is required
	if (waybillId == 0)
	{
		return nullptr;
	}

	// Load the waybill row, a missing waybill is reported back as null
	WaybillDAO waybillDAO;
	const PtrWaybillDO row = waybillDAO.selectDetailById(waybillId);
	if (!row)
	{
		return nullptr;
	}

	// Domain model conversion: DO -> DTO
	auto vo = WaybillDetailDTO::createShared();
	vo->waybillId = row->getWaybillId();
	vo->waybillNumber = row->getWaybillNumber();
	vo->waybillStatus = row->getWaybillStatus();
	vo->routeName = row->getRouteName();
	vo->leadSealNumber = row->getLeadSealNumber();

	// Names which live in other tables, the waybill only keeps the ids
	fillDriver(vo, static_cast<int64_t>(row->getDriverId()));
	fillVehicle(vo, static_cast<int64_t>(row->getVehicleId()));

	return vo;
}

int64_t WaybillService::modifyVoucher(const ModifyLoadUnloadDTO::Wrapper& dto)
{
	// 1. 参数校验：凭证主键必须是正整数
	if (!dto || !dto->voucherId) return WAYBILL_RESULT_PARAM_INVALID;
	const int64_t voucherId = dto->voucherId.getValue(0);
	if (voucherId <= 0) return WAYBILL_RESULT_PARAM_INVALID;

	try
	{
		// 2. 凭证必须存在，并能反查所属运单
		WaybillVoucherDAO voucherDAO;
		auto old = voucherDAO.selectById(static_cast<uint64_t>(voucherId));
		if (!old) return WAYBILL_RESULT_NOT_FOUND;

		// 3. 所属运单不能已作废
		WaybillDAO waybillDAO;
		const int64_t state = checkWaybillEditable(waybillDAO, old->getWaybillId());
		if (state != WAYBILL_RESULT_OK) return state;

		// 4. 只允许改附件和位置信息，waybillId / type 不接受修改
		WaybillVoucherDO data;
		data.setWaybillVoucherId(static_cast<uint64_t>(voucherId));
		if (dto->attachment) data.setAttachment(dto->attachment.getValue(""));
		if (dto->sceneAttachment) data.setSceneAttachment(dto->sceneAttachment.getValue(""));
		if (dto->poundListAttachment) data.setPoundListAttachment(dto->poundListAttachment.getValue(""));
		if (dto->location) data.setLocation(dto->location.getValue(""));
		if (dto->longitude) data.setLongitude(dto->longitude.getValue(""));
		if (dto->latitude) data.setLatitude(dto->latitude.getValue(""));

		// 5. 落库：受影响行数为 0 说明内容没变，不是失败
		voucherDAO.updateVoucher(data);

		// 6. 磅重与操作时间存在运单行上，类型以库里已有的为准
		const int32_t type = dto->type ? dto->type.getValue(old->getType()) : old->getType();
		if (hasText(dto->operateTime))
		{
			waybillDAO.updateLoadUnloadInfo(old->getWaybillId(), type,
				dto->operateTime.getValue(""),
				dto->poundWeight ? dto->poundWeight.getValue(0.0) : 0.0);
		}

		return voucherId;
	}
	catch (const std::exception&)
	{
		return WAYBILL_RESULT_DB_FAILED;
	}
}

int64_t WaybillService::modifyLeadSeal(const ModifyLeadSealDTO::Wrapper& dto)
{
	// 1. 参数校验：运单主键必填，铅封号不能为空且不超过列宽 varchar(1000)
	if (!dto || !dto->waybillId || !hasText(dto->leadSealNumber))
		return WAYBILL_RESULT_PARAM_INVALID;

	const int64_t waybillId = dto->waybillId.getValue(0);
	if (waybillId <= 0 || dto->leadSealNumber->size() > 1000)
		return WAYBILL_RESULT_PARAM_INVALID;

	try
	{
		// 2. 运单必须存在且未作废
		WaybillDAO waybillDAO;
		const int64_t state = checkWaybillEditable(waybillDAO, waybillId);
		if (state != WAYBILL_RESULT_OK) return state;

		// 3. 更新，同样不把 0 行当成失败
		waybillDAO.updateLeadSealNumber(waybillId, dto->leadSealNumber.getValue(""));
		return waybillId;
	}
	catch (const std::exception&)
	{
		return WAYBILL_RESULT_DB_FAILED;
	}
}

LoadUnloadDetailDTO::Wrapper WaybillService::queryLoadUnloadDetail(int64_t voucherId)
{
	if (voucherId <= 0)
		return nullptr;

	// 1. Load the voucher row, a missing record is reported back as null
	WaybillVoucherDAO voucherDAO;
	const PtrWaybillVoucherDO row = voucherDAO.selectById(static_cast<uint64_t>(voucherId));
	if (!row)
		return nullptr;

	// 2. Columns stored in the voucher table
	auto vo = LoadUnloadDetailDTO::createShared();
	vo->voucherId = row->getWaybillVoucherId();
	vo->waybillId = row->getWaybillId();
	vo->type = row->getType();
	vo->location = row->getLocation();
	vo->longitude = row->getLongitude();
	vo->latitude = row->getLatitude();
	vo->attachment = row->getAttachment();
	vo->sceneAttachment = row->getSceneAttachment();
	vo->poundListAttachment = row->getPoundListAttachment();

	// 3. The pound weight and the operation time live in the waybill row,
	// the loading columns are used for type 1/101, otherwise the unloading ones
	vo->poundWeight = 0.0;
	vo->operateTime = "";
	WaybillDAO waybillDAO;
	const PtrWaybillDO waybill = waybillDAO.selectDetailById(row->getWaybillId());
	if (waybill)
	{
		const bool isLoading = (row->getType() == VOUCHER_TYPE_LOADING
			|| row->getType() == VOUCHER_TYPE_CONTAINER_LOADING);
		vo->operateTime = isLoading ? waybill->getLoadTime() : waybill->getUnloadTime();
		vo->poundWeight = isLoading
			? waybill->getLoadPoundListQuantity()
			: waybill->getUnloadPoundListQuantity();
	}

	return vo;
}
