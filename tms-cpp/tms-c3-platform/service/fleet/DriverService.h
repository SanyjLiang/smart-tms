#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:08:56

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
#ifndef _SAMPLE_SERVICE_
#define _SAMPLE_SERVICE_
//#include "domain/vo/sample/SampleVO.h"
//#include "domain/query/sample/SampleQuery.h"
//#include "domain/dto/sample/SampleDTO.h"
#include "domain/GlobalInclude.h"
#include "domain/dto/fleet/FleetDriverAddDTO.h"
//#include <iostream>

class DriverService {
public:
	// 批量添加司机
	int addDriverBatch(const oatpp::UInt64& fleet, const FleetDriverAddDTO::Wrapper Pdto, const PayloadDTO& payload);		// 不需要 VO 展示，所以返回 int 数据
	//// 移除司机
	bool removeDriver(const oatpp::UInt64& fleet, const oatpp::UInt64& driverId);
};

#endif // !_SAMPLE_SERVICE_

