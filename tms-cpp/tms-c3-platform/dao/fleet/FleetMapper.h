#ifndef _FLEET_MAPPER_
#define _FLEET_MAPPER_

#include "Mapper.h"
#include "domain/do/FleetDO.h"

/**
 * Result mapper of the fleet detail query.
 */
class FleetMapper : public Mapper<PtrFleetDO>
{
public:
	PtrFleetDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<FleetDO>();

		data->setFleetId(resultSet->getUInt64("fleet_id"));
		data->setShorthandCode(resultSet->isNull("shorthand_code") ? "" :
			resultSet->getString("shorthand_code").asStdString());
		data->setManagerId(resultSet->isNull("manager_id") ? 0 :
			resultSet->getUInt64("manager_id"));
		data->setFleetName(resultSet->getString("fleet_name").asStdString());
		data->setCaptainName(resultSet->isNull("captain_name") ? "" :
			resultSet->getString("captain_name").asStdString());
		data->setCaptainPhone(resultSet->isNull("captain_phone") ? "" :
			resultSet->getString("captain_phone").asStdString());
		data->setCaptainIdCard(resultSet->isNull("captain_id_card") ? "" :
			resultSet->getString("captain_id_card").asStdString());
		data->setCaptainIdCardFrontPic(
			resultSet->isNull("captain_id_card_front_pic") ? "" :
			resultSet->getString("captain_id_card_front_pic").asStdString());
		data->setCaptainIdCardBackPic(
			resultSet->isNull("captain_id_card_back_pic") ? "" :
			resultSet->getString("captain_id_card_back_pic").asStdString());
		data->setRemark(resultSet->isNull("remark") ? "" :
			resultSet->getString("remark").asStdString());
		data->setCreateUserName(resultSet->getString("create_user_name").asStdString());
		data->setCreateTime(resultSet->getString("create_time").asStdString());
		return data;
	}
};

// 将列表查询的一行结果映射为车队对象
class FleetListMapper : public Mapper<PtrFleetDO>
{
public:
	PtrFleetDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<FleetDO>();

		data->setFleetId(resultSet->getUInt64("fleet_id"));
		data->setFleetName(resultSet->getString("fleet_name").asStdString());

		// 车队长和联系方式允许为空
		data->setCaptainName(resultSet->isNull("captain_name") ? "" :
			resultSet->getString("captain_name").asStdString());
		data->setCaptainPhone(resultSet->isNull("captain_phone") ? "" :
			resultSet->getString("captain_phone").asStdString());
		data->setAuditStatus(resultSet->getInt("audit_status"));  
		return data;
	}
};

#endif // !_FLEET_MAPPER_
