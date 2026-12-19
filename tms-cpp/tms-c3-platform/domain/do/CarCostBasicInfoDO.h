#pragma once
#ifndef _CAR_COST_BASIC_INFO_DO_H_
#define _CAR_COST_BASIC_INFO_DO_H_
#include "DoInclude.h"

#include <cstdint>
/**
 * 自有车-基本信息表数据库实体
 */
class CarCostBasicInfoDO : public BaseDO
{
	// 主键ID
	MYSQL_SYNTHESIZE(uint64_t, basicInfoId, BasicInfoId);
	// 企业ID
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// 运单ID
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// 高速里程
	MYSQL_SYNTHESIZE(string, highSpeedMileage, HighSpeedMileage);
	// 低速里程
	MYSQL_SYNTHESIZE(string, lowSpeedMileage, LowSpeedMileage);
	// GPS里程
	MYSQL_SYNTHESIZE(string, gpsMileage, GpsMileage);
	// 油耗
	MYSQL_SYNTHESIZE(string, oilConsumption, OilConsumption);
	// 提成工资
	MYSQL_SYNTHESIZE(string, commissionSalary, CommissionSalary);
	// 基本工资
	MYSQL_SYNTHESIZE(string, basicSalary, BasicSalary);
	// 补助津贴
	MYSQL_SYNTHESIZE(string, allowance, Allowance);
	// 出勤天数
	MYSQL_SYNTHESIZE(int, attendanceDays, AttendanceDays);
	// 工资合计
	MYSQL_SYNTHESIZE(string, salaryTotal, SalaryTotal);
	// 确认标识
	MYSQL_SYNTHESIZE(int, confirmFlag, ConfirmFlag);
	// 创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// 更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	CarCostBasicInfoDO() : BaseDO("t_car_cost_basic_info")
	{
		MYSQL_ADD_FIELD_PK("basic_info_id", "ull", basicInfoId);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD("waybill_id", "ull", waybillId);
		MYSQL_ADD_FIELD("high_speed_mileage", "s", highSpeedMileage);
		MYSQL_ADD_FIELD("low_speed_mileage", "s", lowSpeedMileage);
		MYSQL_ADD_FIELD("gps_mileage", "s", gpsMileage);
		MYSQL_ADD_FIELD("oil_consumption", "s", oilConsumption);
		MYSQL_ADD_FIELD("commission_salary", "s", commissionSalary);
		MYSQL_ADD_FIELD("basic_salary", "s", basicSalary);
		MYSQL_ADD_FIELD("allowance", "s", allowance);
		MYSQL_ADD_FIELD("attendance_days", "i", attendanceDays);
		MYSQL_ADD_FIELD("salary_total", "s", salaryTotal);
		MYSQL_ADD_FIELD("confirm_flag", "i", confirmFlag);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<CarCostBasicInfoDO> PtrCarCostBasicInfoDO;
#endif // !_CAR_COST_BASIC_INFO_DO_H_