#include "stdafx.h"
#include "LoadUnloadDetailService.h"
#include "dao/waybill/LoadUnloadDetailDAO.h"

LoadUnloadDetailDTO::Wrapper LoadUnloadDetailService::queryLoadUnloadDetail(
	const LoadUnloadDetailQuery::Wrapper& query)
{
	LoadUnloadDetailDAO dao;
	auto row = dao.selectByVoucherId(query);
	if (!row)
		return nullptr;

	auto dto = LoadUnloadDetailDTO::createShared();
	dto->voucherId = static_cast<uint64_t>(row->getWaybillVoucherId());
	dto->waybillId = static_cast<uint64_t>(row->getWaybillId());
	dto->type = row->getType();
	dto->location = oatpp::String(row->getLocation());
	dto->longitude = oatpp::String(std::to_string(row->getLongitude()));
	dto->latitude = oatpp::String(std::to_string(row->getLatitude()));
	dto->attachment = oatpp::String(row->getAttachment());
	dto->sceneAttachment = oatpp::String(row->getSceneAttachment());
	dto->poundListAttachment = oatpp::String(row->getPoundListAttachment());
	dto->operateTime = oatpp::String(row->getCreateTime());
	return dto;
}
