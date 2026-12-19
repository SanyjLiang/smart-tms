#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Lunan
 @Date: 2026/12/1 10:10:00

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
#ifndef _FLEETVEHICLEINFOCACHE_H_
#define _FLEETVEHICLEINFOCACHE_H_

#include <string>

/**
 * 车队车辆缓存组件，使用Redis存储车队车辆信息
 */
class FleetVehicleInfoCache
{
private:
	// 车队唯一标识
	std::string fid;
	// 企业唯一标识
	std::string eid;
	// 缓存key：fleet:vehicle:{fleetId}:{enterpriseId}
	std::string key;
public:
	/**
	 * 构造函数
	 * @param fid 车队唯一标识
	 * @param eid 企业唯一标识
	 */
	FleetVehicleInfoCache(const std::string& fid, const std::string& eid);

	/**
	 * 设置当前车队车辆信息缓存
	 * @param fleetVehicleInfo 车队车辆信息
	 * @param ttl 缓存有效期，单位秒
	 * @return 成功返回true，失败返回false
	 */
	bool setCurrentFleetVehicleInfoCache(const std::string& fleetVehicleInfo, long ttl);

	/**
	 * 移除当前车队车辆信息缓存
	 * @return 成功返回true，失败返回false
	 */
	bool remCurrentFleetVehicleInfoCache();

	/**
	 * 从缓存中获取当前车队车辆信息
	 * @return 车队车辆信息
	 */
	std::string getCurrentFleetVehicleInfoFromCache();
};

#endif // !_FLEETVEHICLEINFOCACHE_H_