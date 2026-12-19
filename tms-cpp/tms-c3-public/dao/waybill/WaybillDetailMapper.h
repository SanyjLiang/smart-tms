#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/29 14:30:00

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
#ifndef _WAYBILL_DETAIL_MAPPER_
#define _WAYBILL_DETAIL_MAPPER_

#include <cstdint>
#include <string>
#include <mysql/jdbc.h>
#include "Mapper.h"
#include "../../domain/do/WaybillDO.h"
#include "../../domain/do/WaybillGoodsDO.h"
#include "../../domain/do/WaybillPathDO.h"

/**
 * Result mappers of the waybill detail query.
 * Only the columns used by the detail interfaces are selected, so every
 * mapper reads the columns by the position declared in the SQL statement.
 * A column that is not selected in the SQL must not be read here.
 */

// t_waybill columns: waybill_id, waybill_number, waybill_status, order_id,
// order_type, lead_seal_number, container_number, driver_id, vehicle_id,
// fleet_id, receive_amount, payable_amount, paid_amount,
// load_pound_list_quantity, unload_pound_list_quantity,
// sign_pound_list_quantity, remark, load_time, unload_time,
// create_user_name, create_time, route_name
class WaybillDetailMapper : public Mapper<PtrWaybillDO>
{
public:
	PtrWaybillDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<WaybillDO>();
		data->setWaybillId(resultSet->getUInt64(1));
		data->setWaybillNumber(resultSet->getString(2));
		data->setWaybillStatus(resultSet->getInt(3));
		data->setOrderId(resultSet->getUInt64(4));
		data->setOrderType(resultSet->getInt(5));
		data->setLeadSealNumber(resultSet->getString(6));
		data->setContainerNumber(resultSet->getString(7));
		data->setDriverId(resultSet->getUInt64(8));
		data->setVehicleId(resultSet->getUInt64(9));
		data->setFleetId(resultSet->getUInt64(10));
		data->setReceiveAmount(resultSet->getDouble(11));
		data->setPayableAmount(resultSet->getDouble(12));
		data->setPaidAmount(resultSet->getDouble(13));
		data->setLoadPoundListQuantity(resultSet->getDouble(14));
		data->setUnloadPoundListQuantity(resultSet->getDouble(15));
		data->setSignPoundListQuantity(resultSet->getDouble(16));
		data->setRemark(resultSet->getString(17));
		data->setLoadTime(resultSet->getString(18));
		data->setUnloadTime(resultSet->getString(19));
		data->setCreateUserName(resultSet->getString(20));
		data->setCreateTime(resultSet->getString(21));
		data->setRouteName(resultSet->getString(22));
		return data;
	}
};

// t_waybill_goods columns: waybill_goods_id, waybill_id, goods_type,
// goods_name, goods_quantity, goods_unit
class WaybillGoodsMapper : public Mapper<WaybillGoodsDO>
{
public:
	WaybillGoodsDO mapper(ResultSet* resultSet) const override
	{
		WaybillGoodsDO data;
		data.setWaybillGoodsId(resultSet->getUInt64(1));
		data.setWaybillId(resultSet->getUInt64(2));
		data.setGoodsType(resultSet->getString(3));
		data.setGoodsName(resultSet->getString(4));
		data.setGoodsQuantity(resultSet->getDouble(5));
		data.setGoodsUnit(resultSet->getInt(6));
		return data;
	}
};

// t_waybill_path columns: waybill_path_id, waybill_id, type, province_name,
// city_name, district_name, address, contact_name, contact_phone,
// longitude, latitude
class WaybillPathMapper : public Mapper<WaybillPathDO>
{
public:
	WaybillPathDO mapper(ResultSet* resultSet) const override
	{
		WaybillPathDO data;
		data.setWaybillPathId(resultSet->getUInt64(1));
		data.setWaybillId(resultSet->getString(2));
		data.setType(resultSet->getInt(3));
		data.setProvinceName(resultSet->getString(4));
		data.setCityName(resultSet->getString(5));
		data.setDistrictName(resultSet->getString(6));
		data.setAddress(resultSet->getString(7));
		data.setContactName(resultSet->getString(8));
		data.setContactPhone(resultSet->getString(9));
		data.setLongitude(resultSet->getDouble(10));
		data.setLatitude(resultSet->getDouble(11));
		return data;
	}
};

#endif // !_WAYBILL_DETAIL_MAPPER_