#pragma once

#ifndef _CAR_COST_OIL_PAY_DO_
#define _CAR_COST_OIL_PAY_DO_
#include "../DoInclude.h"


class CarCostOilPayDO : public BaseDO
{
	// 油费支出ID
	MYSQL_SYNTHESIZE(uint64_t, oilPayId, OilPayId);
	// 运单ID
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// 企业ID
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	//司机ID
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	// 车辆ID
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	// 油卡ID
	MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
	// 燃料类型
	MYSQL_SYNTHESIZE(uint64_t, fuelType, FuelType);
	// 分类ID
	MYSQL_SYNTHESIZE(uint64_t, categoryId, CategoryId);
	// 费用类型
	MYSQL_SYNTHESIZE(int, costType, CostType);
	// 分类名字 
	MYSQL_SYNTHESIZE(string, categoryName, CategoryName);
	// 支付方式
	MYSQL_SYNTHESIZE(int, payMode, PayMode);
	// 支出金额
	MYSQL_SYNTHESIZE(double, amount, Amount);
	// 升数
	MYSQL_SYNTHESIZE(double, oilConsumption, OilConsumption);
	// 附件
	MYSQL_SYNTHESIZE(string, attachment, Attachment);
	// 备注
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// 审核状态
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// 审核备注
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	// 创建人
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// 创建人名字
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// 创建人类型
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	// 创建人类型描述
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	// 创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// 更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	CarCostOilPayDO() : BaseDO("t_car_cost_oil_pay")
	{
		MYSQL_ADD_FIELD_PK("oil_pay_id", "ull", oilPayId);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ull", waybillId, true);
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
		MYSQL_ADD_FIELD_NULLABLE("oil_card_id", "ull", oilCardId, true);
		MYSQL_ADD_FIELD("fuel_type", "ull", fuelType);
		MYSQL_ADD_FIELD("category_id", "ull", categoryId);
		MYSQL_ADD_FIELD("cost_type", "i", costType);
		MYSQL_ADD_FIELD("category_name", "s", categoryName);
		MYSQL_ADD_FIELD("pay_mode", "i", payMode);
		MYSQL_ADD_FIELD("amount", "d", amount);
		MYSQL_ADD_FIELD_NULLABLE("oil_consumption", "d", oilConsumption, true);
		MYSQL_ADD_FIELD_NULLABLE("attachment", "s", attachment, true);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD_NULLABLE("audit_remark", "s", auditRemark, true);
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

// 给CarCostOilPayDO智能指针设定一个别名方便使用
typedef std::shared_ptr<CarCostOilPayDO> PtrCarCostOilPayDO;
#endif // !_CAR_COST_OIL_PAY_DO_





