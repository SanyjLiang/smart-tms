#include "stdafx.h"
#include "GoodsHandleService.h"
#include "dao/waybill/goodshandle/GoodsHandleDAO.h"

#include <cstdlib>
#include <stdexcept>
#include <string>

// Query the load / unload record list of one waybill
GoodsHandleRecordListDTO::Wrapper HandleRecordListService::getList(const GoodsHandleRecordListQuery::Wrapper& recordListQuery)
{
	// The rows list is initialized by the DTO itself
	auto resDto = GoodsHandleRecordListDTO::createShared();

	HandleRecordDAO handleDao;
	auto voucherList = handleDao.selectWaybillVoucherListWithCondition(recordListQuery);

	for (const auto& voucher : voucherList)
	{
		if (!voucher)
		{
			throw std::runtime_error("load / unload record list contains a null element");
		}
		auto item = GoodsHandleRecordDTO::createShared();
		item->voucherId = oatpp::UInt64(static_cast<uint64_t>(voucher->getWaybillVoucherId()));
		item->type = voucher->getType();
		item->location = voucher->getLocation();
		item->operateTime = voucher->getCreateTime();
		resDto->rows->push_back(item);
	}

	return resDto;
}

// Query one load / unload record detail
GoodsHandleRecordDetailDTO::Wrapper HandleRecordDetailService::getDetail(const GoodsHandleRecordDetailQuery::Wrapper& recordQuery)
{
	HandleRecordDAO handleDao;
	auto voucher = handleDao.selectWaybillVoucherWithCondition(recordQuery);
	if (!voucher)
	{
		throw std::runtime_error("load / unload record not found");
	}

	auto detail = GoodsHandleRecordDetailDTO::createShared();
	detail->voucherId = oatpp::UInt64(static_cast<uint64_t>(voucher->getWaybillVoucherId()));
	detail->waybillId = oatpp::UInt64(static_cast<uint64_t>(voucher->getWaybillId()));
	detail->type = voucher->getType();
	detail->location = voucher->getLocation();
	detail->longitude = voucher->getLongitude();
	detail->latitude = voucher->getLatitude();
	detail->attachment = voucher->getAttachment();
	detail->sceneAttachment = voucher->getSceneAttachment();
	detail->poundListAttachment = voucher->getPoundListAttachment();
	detail->operateTime = voucher->getCreateTime();

	// The pound weight is not stored in the voucher table, take it from the waybill
	auto waybill = handleDao.selectWaybillById(voucher->getWaybillId());
	if (waybill)
	{
		const std::string pound = voucher->getType() == 1
			? waybill->getLoadPoundListQuantity()
			: waybill->getUnloadPoundListQuantity();
		if (!pound.empty())
		{
			detail->poundWeight = oatpp::Float64(std::strtod(pound.c_str(), nullptr));
		}
	}

	return detail;
}
