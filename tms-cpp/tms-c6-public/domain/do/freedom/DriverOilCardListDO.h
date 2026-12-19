#pragma once
#ifndef _DRIVEROILCARDLIST_DO_
#define _DRIVEROILCARDLIST_DO_
#include "../DoInclude.h"

/**
 * 司机油卡表DO类，对应 t_oil_card
 */
class DriverOilCardListDO : public BaseDO
{
	// ID
	MYSQL_SYNTHESIZE(string, oil_card_id, Oil_card_id);
	// 主卡ID
	MYSQL_SYNTHESIZE(string, master_oil_card_id, Master_oil_card_id);
	// 油卡号
	MYSQL_SYNTHESIZE(string, oil_card_no, Oil_card_no);
	// 所属公司
	MYSQL_SYNTHESIZE(string, enterprise_id, Enterprise_id);
	// 类型：1专卡 2副卡
	MYSQL_SYNTHESIZE(int, type, Type);
	// 燃料类型
	MYSQL_SYNTHESIZE(int, fuel_type, Fuel_type);
	// 品牌
	MYSQL_SYNTHESIZE(string, brand, Brand);
	// 用途
	MYSQL_SYNTHESIZE(string, purpose, Purpose);
	// 领卡人
	MYSQL_SYNTHESIZE(string, receive_user_id, Receive_user_id);
	// 持卡人
	MYSQL_SYNTHESIZE(string, use_driver_id, Use_driver_id);
	// 持卡车
	MYSQL_SYNTHESIZE(string, use_vehicle_id, Use_vehicle_id);
	// 持卡时间
	MYSQL_SYNTHESIZE(string, use_time, Use_time);
	// 期初余额
	MYSQL_SYNTHESIZE(double, begin_balance, Begin_balance);
	// 余额
	MYSQL_SYNTHESIZE(double, balance, Balance);
	// 待分配金额
	MYSQL_SYNTHESIZE(double, pre_distribution_balance, Pre_distribution_balance);
	// 计划充值金额
	MYSQL_SYNTHESIZE(double, pre_recharge_amount, Pre_recharge_amount);
	// 密码
	MYSQL_SYNTHESIZE(string, password, Password);
	// 备注
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// 是否定点加油
	MYSQL_SYNTHESIZE(bool, fixed_point_flag, Fixed_point_flag);
	// 禁用状态
	MYSQL_SYNTHESIZE(bool, disabled_flag, Disabled_flag);
	// 删除状态
	MYSQL_SYNTHESIZE(bool, deleted_flag, Deleted_flag);
	// 创建人ID
	MYSQL_SYNTHESIZE(string, create_user_id, Create_user_id);
	// 创建人
	MYSQL_SYNTHESIZE(string, create_user_name, Create_user_name);
	// 更新时间
	MYSQL_SYNTHESIZE(string, update_time, Update_time);
	// 创建时间
	MYSQL_SYNTHESIZE(string, create_time, Create_time);

public:
	DriverOilCardListDO() : BaseDO("t_oil_card")
	{
		// ID
		MYSQL_ADD_FIELD_PK("oil_card_id", "s", oil_card_id);
		// 主卡ID
		MYSQL_ADD_FIELD("master_oil_card_id", "s", master_oil_card_id);
		// 油卡号
		MYSQL_ADD_FIELD("oil_card_no", "s", oil_card_no);
		// 所属公司
		MYSQL_ADD_FIELD("enterprise_id", "s", enterprise_id);
		// 类型：1专卡 2副卡
		MYSQL_ADD_FIELD("type", "i", type);
		// 燃料类型
		MYSQL_ADD_FIELD("fuel_type", "i", fuel_type);
		// 品牌
		MYSQL_ADD_FIELD("brand", "s", brand);
		// 用途
		MYSQL_ADD_FIELD("purpose", "s", purpose);
		// 领卡人
		MYSQL_ADD_FIELD("receive_user_id", "s", receive_user_id);
		// 持卡人
		MYSQL_ADD_FIELD("use_driver_id", "s", use_driver_id);
		// 持卡车
		MYSQL_ADD_FIELD("use_vehicle_id", "s", use_vehicle_id);
		// 持卡时间
		MYSQL_ADD_FIELD("use_time", "s", use_time);
		// 期初余额
		MYSQL_ADD_FIELD("begin_balance", "d", begin_balance);
		// 余额
		MYSQL_ADD_FIELD("balance", "d", balance);
		// 待分配金额
		MYSQL_ADD_FIELD("pre_distribution_balance", "d", pre_distribution_balance);
		// 计划充值金额
		MYSQL_ADD_FIELD("pre_recharge_amount", "d", pre_recharge_amount);
		// 密码
		MYSQL_ADD_FIELD("password", "s", password);
		// 备注
		MYSQL_ADD_FIELD("remark", "s", remark);
		// 是否定点加油
		MYSQL_ADD_FIELD("fixed_point_flag", "b", fixed_point_flag);
		// 禁用状态
		MYSQL_ADD_FIELD("disabled_flag", "b", disabled_flag);
		// 删除状态
		MYSQL_ADD_FIELD("deleted_flag", "b", deleted_flag);
		// 创建人ID
		MYSQL_ADD_FIELD("create_user_id", "s", create_user_id);
		// 创建人
		MYSQL_ADD_FIELD("create_user_name", "s", create_user_name);
		// 更新时间
		MYSQL_ADD_FIELD("update_time", "s", update_time);
		// 创建时间
		MYSQL_ADD_FIELD("create_time", "s", create_time);
	}
};

// 给DriverOilCardListDO智能指针设定一个别名方便使用
typedef std::shared_ptr<DriverOilCardListDO> PtrDriverOilCardListDO;
#endif // !_DRIVEROILCARDLIST_DO_
