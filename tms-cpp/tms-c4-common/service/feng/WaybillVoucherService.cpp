#include "stdafx.h"
#include "WaybillVoucherService.h"
#include "../../domain/do/feng/WaybillDOLoad.h"
#include "../../domain/do/feng/WaybillVoucherLoadDO.h"
#include "../../domain/dto/CommonDTO.h"
#include "../../domain/dto/feng/ADD_loadingDTO.h"
#include <sstream>
#include <iomanip>
#include <chrono>

int64_t WaybillVoucherService::countAttachmentNum(const std::string& attachStr)
{
	if (attachStr.empty())
		return 0;
	int64_t cnt = 1;
	for (auto ch : attachStr)
	{
		if (ch == ',')
			cnt++;
	}
	return cnt;
}

oatpp::List<LoadingListVO::Wrapper> WaybillVoucherService::getListByWaybillId(oatpp::Int64 waybillId)
{
	auto list = oatpp::List<LoadingListVO::Wrapper>::createShared();
	WaybillVoucherDAO dao;
	std::list<PtrWaybillVoucherDO> doList = dao.selectListByWaybillId(waybillId);
	auto detailRes = dao.selectDetailByWaybillId(waybillId);
	for (auto& item : doList)
	{
		auto vo = LoadingListVO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(vo, (*item),
			waybill_id, WaybillId,
			type, Type,
			create_time, CreateTime
		);

		if (detailRes.waybill != nullptr)
		{
			auto& waybillDO = *detailRes.waybill;
			if (item->getType() == 1)
			{
				vo->load_pound_list_quantity = waybillDO.getLoadPoundListQuantity();
			}
			else if (item->getType() == 2)
			{
				vo->unload_pound_list_quantity = waybillDO.getUnloadPoundListQuantity();
			}
		}

		vo->attachment_count = countAttachmentNum(item->getAttachment());
		vo->scene_attachment_count = countAttachmentNum(item->getSceneAttachment());
		vo->pound_list_attachment_count = countAttachmentNum(item->getPoundListAttachment());

		list->push_back(vo);
	}
	return list;
}

LoadingVO::Wrapper WaybillVoucherService::getByWaybillId(oatpp::Int64 waybillId)
{
	WaybillVoucherDAO dao;
	auto result = dao.selectDetailByWaybillId(waybillId);
	if (result.voucher == nullptr)
	{
		return nullptr;
	}
	auto& item = *result.voucher;

	auto vo = LoadingVO::createShared();
	ZO_STAR_DOMAIN_DO_TO_DTO(vo, item,
		waybill_id, WaybillId,
		type, Type,
		create_time, CreateTime,
		attachment, Attachment,
		scene_attachment, SceneAttachment
	);

	if (result.waybill != nullptr)
	{
		auto& waybillDO = *result.waybill;
		if (item.getType() == 1)
		{
			vo->load_pound_list_quantity = waybillDO.getLoadPoundListQuantity();
		}
		else if (item.getType() == 2)
		{
			vo->unload_pound_list_quantity = waybillDO.getUnloadPoundListQuantity();
		}
	}

	return vo;
}

bool WaybillVoucherService::saveData(const ADD_loadingDTO::Wrapper& dto)
{
	WaybillVoucherDO data;
	// DTO -> DO
	data.setWaybillId(dto->waybill_id);
	data.setType(dto->type);
	data.setAttachment(dto->attachment);
	data.setSceneAttachment(dto->scene_attachment);
	data.setPoundListAttachment(dto->pound_list_attachment);
	data.setLocation(dto->location);
	data.setLongitude(dto->longitude);
	data.setLatitude(dto->latitude);

	WaybillVoucherDAO dao;
	bool insertOk = dao.insert(data);
	if (!insertOk)
	{
		return false;
	}

	double poundVal = 0.0;
	std::string timeVal;
	if (dto->type == 1)
	{
		if (dto->load_pound_list_quantity)
			poundVal = *dto->load_pound_list_quantity;
		if (dto->load_time)
			timeVal = *dto->load_time;
	}
	else
	{
		if (dto->unload_pound_list_quantity)
			poundVal = *dto->unload_pound_list_quantity;
		if (dto->unload_time)
			timeVal = *dto->unload_time;
	}
	bool updateOk = dao.updateWaybillPoundByType(dto->waybill_id, dto->type, poundVal, timeVal);
	return updateOk;
}
