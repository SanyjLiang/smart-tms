#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/13 10:00:00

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
#ifndef _WAYBILL_CONVERTER_H_
#define _WAYBILL_CONVERTER_H_

#include "dao/waybill/WaybillLoadUnloadDAO.h"
#include "domain/dto/waybill/WaybillDTO.h"

/**
 * Build the load / unload detail payload from a database row.
 * @param row record row
 * @return detail payload
 */
inline LoadUnloadDetailDTO::Wrapper toLoadUnloadDetailDTO(const WaybillVoucherRow& row)
{
	auto detail = LoadUnloadDetailDTO::createShared();
	detail->voucherId = row.voucherId;
	detail->waybillId = row.waybillId;
	detail->type = row.type;
	detail->location = row.location;
	detail->longitude = row.longitude;
	detail->latitude = row.latitude;
	detail->attachment = row.attachment;
	detail->sceneAttachment = row.sceneAttachment;
	detail->poundListAttachment = row.poundListAttachment;
	detail->operateTime = row.createTime;
	return detail;
}

/**
 * Copy the request body fields into a record row.
 * @param dto request body
 * @param row output record row
 */
inline void fillVoucherRow(const LoadUnloadAddDTO::Wrapper& dto, WaybillVoucherRow& row)
{
	row.waybillId = dto->waybillId ? dto->waybillId.getValue(0) : 0;
	row.type = dto->type ? dto->type.getValue(0) : 0;
	row.attachment = dto->attachment ? dto->attachment.getValue("") : "";
	row.sceneAttachment = dto->sceneAttachment ? dto->sceneAttachment.getValue("") : "";
	row.poundListAttachment = dto->poundListAttachment ? dto->poundListAttachment.getValue("") : "";
	row.location = dto->location ? dto->location.getValue("") : "";
	row.longitude = dto->longitude ? dto->longitude.getValue("") : "";
	row.latitude = dto->latitude ? dto->latitude.getValue("") : "";
	row.createTime = dto->operateTime ? dto->operateTime.getValue("") : "";
}
#endif // !_WAYBILL_CONVERTER_H_
