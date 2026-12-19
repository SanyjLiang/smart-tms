/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:54:02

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
#include "stdafx.h"
#include "driverController.h"
#include "service/fleet/DriverService.h"
#include "domain/bo/FleetDriverInfoCache.h"
#include "dao/fleet/DriverDAO.h"
#include "controller/ApiDeclarativeServicesHelper.h"
#include <iostream>

Int64JsonVO::Wrapper DriverController::execAddDriver(const UInt64& fleetId, const FleetDriverAddDTO::Wrapper Pdto, const PayloadDTO& payload) {
	// 定义返回数据对象
	auto jvo = Int64JsonVO::createShared();

	// 参数校验
	if (!Pdto || !Pdto->driverIds || Pdto->driverIds->size() == 0) {
		jvo->init(nullptr, ResultStatus("driverIds is empty", 40001));		// 失败情况
		return jvo;
	}

	// 检查司机是否在在 t_driver 表中
	DriverDAO dao;
	for (auto driverId : *Pdto->driverIds) {
		if (dao.findFleetDriverId1(driverId) == 0) {
			jvo->init(nullptr, ResultStatus("driver not found", 40009));			// 发现选择的司机中不存在 --> 终止操纵
			return jvo;
		}
	}

	// 这里只需要获取、删减 缓存即可，真正的缓存桥接在某个底层有实现
	auto id = DriverService().addDriverBatch(fleetId, Pdto, payload);
	
	FleetDriverInfoCache cache(std::to_string(*fleetId), std::to_string(payload.getEnterpriseId()), 1, 10);
	//if (cache.getCurrentFleetDriverInfoFromCache() == "") {
	//	std::cerr << "set fleet driver cache failed..." << std::endl;		// 打印获取 redis缓存失败日志，向下继续走 数据库直连
	//}
	cache.remCurrentFleetDriverInfoCache();		// 移除缓存

	// 记录日志
	try {
		API_CLIENT_CREATE(syslogClient, syslogMapper, SyslogApiClient, "syslog");
		auto tracer = DataTracerDTO::createShared();
		tracer->businessId = Int64(fleetId.getValue(0));
		tracer->businessType = Int32(1);
		tracer->businessTypeDesc = ZH_WORDS_GETTER("syslog.type.business.fleet");
		tracer->operateType = Int32(2);		// 更新
		tracer->operateTypeDesc = ZH_WORDS_GETTER("syslog.type.operate.update");
		tracer->operatorId = Int64(std::stoll(payload.getId()));
		tracer->operatorName = String(payload.getUsername());
		tracer->operatorType = Int32(1);		// 员工添加
		tracer->operatorTypeDesc = ZH_WORDS_GETTER("syslog.type.operator.employee");
		auto resp = syslogClient->saveOperateRecord(payload.getToken(), tracer);
		if (resp->getStatusCode() != 200) {
			std::cerr << "syslog returned http" << resp->getStatusCode() << std::endl;
		}
	}
	catch (const exception& e) {
		std::cerr << "syslog saveOperateRecord failed: " << e.what() << std::endl;
	}

	// 执行数据新增
	jvo->success(Int64(id));		// 返回添加人数，id >= 0
	//响应结果
	return jvo;
}

BooleanJsonVO::Wrapper DriverController::execRemoveDriver(const UInt64& fleetId, const UInt64& driverId, const PayloadDTO& payload) {
	// 定义返回数据类型
	auto jvo = BooleanJsonVO::createShared();

	// 参数校验, 检查司机是否在在 t_fleet_item 表中
	DriverDAO dao;
	if (dao.findFleetDriverId2(fleetId, driverId) == 0) {
		jvo->init(nullptr, ResultStatus("driver not in this fleet", 40009));			// 发现选择的司机中不存在 --> 终止操纵
		return jvo;
	}

	// 执行数据消除
	bool res = DriverService().removeDriver(fleetId, driverId);
	if (res) {
		FleetDriverInfoCache cache(std::to_string(*fleetId), std::to_string(payload.getEnterpriseId()), 1, 10);
		cache.remCurrentFleetDriverInfoCache();		// 移除缓存

		// 记录日志
		try {
			API_CLIENT_CREATE(syslogClient, syslogMapper, SyslogApiClient, "syslog");
			auto tracer = DataTracerDTO::createShared();
			tracer->businessId = Int64(fleetId.getValue(0));
			tracer->businessType = Int32(1);
			tracer->businessTypeDesc = ZH_WORDS_GETTER("syslog.type.business.fleet");
			tracer->operateType = Int32(3);		// 删除
			tracer->operateTypeDesc = ZH_WORDS_GETTER("syslog.type.operate.delete");
			tracer->operateContent = String("移除司机 " + std::to_string(driverId.getValue(0)));	// 记清删了哪个司机
			tracer->operatorId = Int64(std::stoll(payload.getId()));
			tracer->operatorName = String(payload.getUsername());
			tracer->operatorType = Int32(1);		// 员工操作
			tracer->operatorTypeDesc = ZH_WORDS_GETTER("syslog.type.operator.employee");
			auto resp = syslogClient->saveOperateRecord(payload.getToken(), tracer);
			if (resp->getStatusCode() != 200) {
				std::cerr << "syslog returned http " << resp->getStatusCode() << std::endl;
			}
		}
		catch (const exception& e) {
			std::cerr << "syslog saveOperateRecord failed: " << e.what() << std::endl;
		}
	}

	if (res) jvo->success(res);
	else jvo->fail(res);
	// 响应结果
	return jvo;
}
