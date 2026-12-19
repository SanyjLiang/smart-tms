#include "stdafx.h"
#include "LoadUnloadService.h"
#include "dao/waybill/WaybillDAO.h"

LoadUnloadRecordListDTO::Wrapper LoadUnloadService::queryRecordList(const LoadUnloadRecordListQuery::Wrapper& query)
{
    if (!query || !query->waybillId || *query->waybillId == 0 ||
        (query->type && *query->type != 1 && *query->type != 2))
        throw std::invalid_argument("Invalid waybillId or type");
    return WaybillDAO::listRecords(*query->waybillId, query->type.getValue(0));
}

LoadUnloadDetailDTO::Wrapper LoadUnloadService::queryDetail(const LoadUnloadDetailQuery::Wrapper& query)
{
    if (!query || !query->voucherId || *query->voucherId == 0)
        throw std::invalid_argument("voucherId is required");
    return WaybillDAO::getRecord(*query->voucherId);
}

LoadUnloadDetailDTO::Wrapper LoadUnloadService::addRecord(const AddLoadUnloadDTO::Wrapper& dto, const PayloadDTO& payload)
{
    if (!dto || !dto->validate().empty()) throw std::invalid_argument(dto ? dto->validate() : "Missing body");
    return WaybillDAO::writeRecord(*dto.get(), 0, payload);
}

LoadUnloadDetailDTO::Wrapper LoadUnloadService::modifyRecord(const ModifyLoadUnloadDTO::Wrapper& dto, const PayloadDTO& payload)
{
    if (!dto || !dto->validate().empty()) throw std::invalid_argument(dto ? dto->validate() : "Missing body");
    return WaybillDAO::writeRecord(*dto.get(), *dto->voucherId, payload);
}
