#pragma once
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
#ifndef _WAYBILL_VOUCHER_MAPPER_
#define _WAYBILL_VOUCHER_MAPPER_

#include <string>
#include "Mapper.h"
#include "../../domain/do/WaybillVoucherDO.h"

/**
 * Result mapper of the loading/unloading voucher list query.
 * The column order must be kept the same as the SELECT statement
 * in WaybillVoucherDAO::selectByWaybillId.
 */
class WaybillVoucherMapper : public Mapper<WaybillVoucherDO>
{
public:
	WaybillVoucherDO mapper(ResultSet* resultSet) const override
	{
		WaybillVoucherDO data;
		data.setWaybillVoucherId(resultSet->getUInt64(1));
		data.setWaybillId(resultSet->getUInt64(2));
		data.setType(resultSet->getInt(3));
		data.setAttachment(resultSet->getString(4));
		data.setSceneAttachment(resultSet->getString(5));
		data.setPoundListAttachment(resultSet->getString(6));
		data.setLocation(resultSet->getString(7));
		data.setLongitude(resultSet->getString(8));
		data.setLatitude(resultSet->getString(9));
		data.setAdcode(resultSet->getString(10));
		data.setCreateUserName(resultSet->getString(11));
		data.setCreateTime(resultSet->getString(12));
		return data;
	}
};

/**
 * Result mapper of the single voucher query, returns a smart pointer and
 * reads the columns by label because the column list is longer.
 */
class PtrWaybillVoucherMapper : public Mapper<PtrWaybillVoucherDO>
{
public:
	PtrWaybillVoucherDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<WaybillVoucherDO>();
		data->setWaybillVoucherId(resultSet->getUInt64("waybill_voucher_id"));
		data->setWaybillId(resultSet->getUInt64("waybill_id"));
		data->setType(resultSet->getInt("type"));
		data->setAttachment(readText(resultSet, "attachment"));
		data->setSceneAttachment(readText(resultSet, "scene_attachment"));
		data->setPoundListAttachment(readText(resultSet, "pound_list_attachment"));
		data->setLocation(readText(resultSet, "location"));
		data->setLongitude(readText(resultSet, "longitude"));
		data->setLatitude(readText(resultSet, "latitude"));
		data->setAdcode(readText(resultSet, "adcode"));
		data->setCreateUserId(resultSet->getUInt64("create_user_id"));
		data->setCreateUserName(readText(resultSet, "create_user_name"));
		data->setCreateUserType(resultSet->getInt("create_user_type"));
		data->setCreateUserTypeDesc(readText(resultSet, "create_user_type_desc"));
		data->setCreateTime(readText(resultSet, "create_time"));
		return data;
	}
private:
	// Read a nullable text column and normalize NULL to an empty string
	static std::string readText(ResultSet* resultSet, const char* columnLabel)
	{
		if (resultSet->isNull(columnLabel))
			return "";
		return resultSet->getString(columnLabel);
	}
};

#endif // !_WAYBILL_VOUCHER_MAPPER_
