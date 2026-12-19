/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:13:11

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
#include "DriverService.h"
#include "domain/do/FleetItemDO.h"
#include "domain/dto/fleet/FleetDriverAddDTO.h"
#include "dao/fleet/DriverDAO.h"
//#include "../../dao/sample/SampleDAO.h"
//#include "id/UuidFacade.h"
//#include "SimpleDateTimeFormat.h"
#include "id/SnowFlake.h"

static uint64_t toUserId(const std::string& s);

int DriverService::addDriverBatch(const oatpp::UInt64& fleetId, const FleetDriverAddDTO::Wrapper Pdto, const PayloadDTO& payload) {		// Pdto成员为 Int64、List<Int64>，每一个 driverId --> 多一项，所以需要以 Pdto->driverIds 作为主循环
	// 传入空列表情况
	if (!Pdto || !Pdto->driverIds || Pdto->driverIds->size() == 0) return 0;
	// 校验 FleetId
	uint64_t fid = fleetId.getValue(0);


	if (fid == 0) return 0;        // body 没传 fleetId 时 getValue(0) 给 0，会插一条 fleet_id=0 的垃圾数据
	//std::string ct = SimpleDateTimeFormat::format();
	std::list<FleetItemDO> dos;
	// 根据选中：司机从 t_driver --> 添加至 t_fleet_items 表
	DriverDAO dao;
	for (auto dto : *Pdto->driverIds.get()) {	// (Int64, list<Int64>)
		// 发现当前插入司机重复，跳过
		if (dao.findFleetDriverId2(*fleetId, dto.getValue(0)) == 1) {		// t_fleet_driver 表中重复 --> continue
			continue;
		}
		
		// 组装DO数据，填入已知的 fleetId --> `fleet_id`、driverId -->`item_id`
		FleetItemDO& data = dos.emplace_back();		// emplace构造返回 FleetItemDO&（元素本身），这里的逻辑是dos作为list最后结果，每轮由data代替搞定每个节点
		//ZO_STAR_DOMAIN_DTO_TO_DO(data, dto, FleetId, fleetId, ItemId, itemId);
		data.setFleetId(fleetId.getValue(0));

		data.setItemId(dto.getValue(0));
		// Generate the primary key with the snowflake algorithm
		data.setFleetItemId(SnowFlake::getInstance()->nextId());
		// item_type = 1 means driver
		data.setItemType(1);
		// Operator id
		data.setCreateUserId(toUserId(payload.getId()));
		// 设置 `create_user_name`
		data.setCreateUserName(payload.getUsername());
		// 时间不用设置，数据库会自行填充
	}
	// 执行数据添加
	if (dos.empty()) return 0;		// 未选择到可选司机
	return DriverDAO().insertBatch(dos);		// DriverDAO 继承了 BaseDAO 中的 insertBatch()，所以不用自己定义
}

bool DriverService::removeDriver(const oatpp::UInt64& fleetId, const oatpp::UInt64& driverId) {

	return DriverDAO().deleteByFleetIdAndDriverId(fleetId.getValue(0), driverId.getValue(0)) > 0;
}










// 直接用 std::stoll 若是空字符串就会报错
static uint64_t toUserId(const std::string& s)
{
	if (s.empty()) return 0;
	try { return std::stoull(s); }
	catch (...) { return 0; }
}