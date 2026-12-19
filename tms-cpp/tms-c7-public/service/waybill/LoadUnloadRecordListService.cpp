#include "stdafx.h"
#include "LoadUnloadRecordListService.h"
#include "dao/waybill/LoadUnloadRecordListDAO.h"

LoadUnloadRecordListDTO::Wrapper LoadUnloadRecordListService::queryLoadUnloadRecordList(
	const LoadUnloadRecordListQuery::Wrapper& query)
{
	auto result = LoadUnloadRecordListDTO::createShared();

	LoadUnloadRecordListDAO dao;
	for (const auto& row : dao.selectRecordList(query))
	{
		auto item = LoadUnloadRecordListItemDTO::createShared();
		item->voucherId = static_cast<int64_t>(row->getWaybillVoucherId());
		item->type = row->getType();
		item->location = oatpp::String(row->getLocation());
		item->operateTime = oatpp::String(row->getCreateTime());
		result->rows->push_back(item);
	}
	return result;
}
