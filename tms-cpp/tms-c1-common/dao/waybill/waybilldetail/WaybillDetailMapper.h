#pragma once
#include "Mapper.h"
#include "domain/do/waybill/WaybillBaseInfoDO.h"
#include"domain/do/waybill/WaybillGoodsDO.h"
#include"domain/do/waybill/WaybillPathDO.h"
//运单基本信息
class PtrWaybillBaseInfoMapper : public Mapper<PtrWaybillBaseInfoDO>
{
public:
	PtrWaybillBaseInfoDO mapper(ResultSet* resultSet) const override
	{
		PtrWaybillBaseInfoDO data=std::make_shared<WaybillBaseInfoDO>();
		data->setWaybillId(std::stoll(resultSet->getString("waybill_id")));
		data->setWaybillNumber(resultSet->getString("waybill_number"));
		data->setWaybillStatus(resultSet->getInt("waybill_status"));
		data->setLeadSealNumber(resultSet->getString("lead_seal_number"));
		data->setRouteName(resultSet->isNull("route_name") ? std::string() : std::string(resultSet->getString("route_name")));
		data->setOrderNo(resultSet->getString("order_no"));
		data->setFleetName(resultSet->getString("fleet_name"));
		data->setDriverName(resultSet->getString("driver_name"));
		data->setVehicleNumber(resultSet->getString("vehicle_number"));
		data->setPayableAmount(resultSet->getString("payable_amount"));
		data->setRemark(resultSet->getString("remark"));


		return data;
	}
};
//运单货物信息
class PtrWaybillGoodsMapper : public Mapper<PtrWaybillGoodsDO>
{
public:
	PtrWaybillGoodsDO mapper(ResultSet* resultSet) const override
	{
		PtrWaybillGoodsDO data = std::make_shared<WaybillGoodsDO>();
		data->setWaybillId(std::stoll(resultSet->getString("waybill_id")));
		data->setWaybillGoodsId(std::stoll(resultSet->getString("waybill_goods_id")));
		data->setGoodsType(resultSet->getString("goods_type"));
		data->setGoodsName(resultSet->getString("goods_name"));
		data->setGoodsUnit(resultSet->getInt("goods_unit"));
		data->setGoodsQuantity(resultSet->getDouble("goods_quantity"));

		return data;
	}
};
//运单线路信息
class PtrWaybillPathMapper : public Mapper<PtrWaybillPathDO>
{
public:
	PtrWaybillPathDO mapper(ResultSet* resultSet) const override
	{
		PtrWaybillPathDO data = std::make_shared<WaybillPathDO>();
		data->setWaybillId(resultSet->getString("waybill_id"));
		data->setWaybillPathId(std::stoll(resultSet->getString("waybill_path_id")));
		data->setType(resultSet->getInt("type"));
		data->setProvinceName(resultSet->getString("province_name"));
		data->setCityName(resultSet->getString("city_name"));
		data->setDistrictName(resultSet->getString("district_name"));
		data->setContactPhone(resultSet->getString("contact_phone"));



		return data;
	}
};