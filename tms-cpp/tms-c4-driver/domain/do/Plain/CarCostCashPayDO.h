#pragma once


#ifndef _CAR_COST_CASH_PAY_DO_
#define _CAR_COST_CASH_PAY_DO_
#include "../DoInclude.h"


class CarCostCashPayDO : public BaseDO
{
	//现金支出ID
	MYSQL_SYNTHESIZE(uint64_t, cashPayId, CashPayId);
	//企业id
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	//运单ID
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	//司机ID
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	//车辆ID
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	//分类ID
	MYSQL_SYNTHESIZE(uint64_t, categoryId, CategoryId);
	//费用类型
	MYSQL_SYNTHESIZE(int, costType, CostType);
	//分类名字
	MYSQL_SYNTHESIZE(string, categoryName, CategoryName);
	//支付方式
	MYSQL_SYNTHESIZE(int, payMode, PayMode);
	//支出金额
	MYSQL_SYNTHESIZE(double, amount, Amount);
	//附件
	MYSQL_SYNTHESIZE(string, attachment, Attachment);
	//备注
	MYSQL_SYNTHESIZE(string, remark, Remark);
	//审核状态
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	//审核备注
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	//创建人
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	//创建人名字
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	//创建人类型
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	//创建人类型描述
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	//创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	//更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	CarCostCashPayDO() : BaseDO("t_car_cost_cash_pay")
	{
		MYSQL_ADD_FIELD_PK("cash_pay_id", "ull", cashPayId);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ull", waybillId, true);
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
		MYSQL_ADD_FIELD("category_id", "ull", categoryId);
		MYSQL_ADD_FIELD("cost_type", "i", costType);
		MYSQL_ADD_FIELD("category_name", "s", categoryName);
		MYSQL_ADD_FIELD("pay_mode", "i", payMode);
		MYSQL_ADD_FIELD("amount", "d", amount);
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

// 给CarCostCashPayDO智能指针设定一个别名方便使用
typedef std::shared_ptr<CarCostCashPayDO> PtrCarCostCashPayDO;
#endif // !_CAR_COST_CASH_PAY_DO_






