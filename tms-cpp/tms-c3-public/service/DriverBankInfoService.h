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

#include "domain/dto/data_selection/DriverBankInfoDTO.h"
#include "domain/vo/data_selection/DriverBankInfoVO.h"
#include "domain/query/data_selection/DriverBankInfoQuery.h"

class DriverBankInfoService
{
public:
	// 通过 driverId 查询多个数据
	oatpp::List<DriverBankInfoListDTO::Wrapper> getDriverBankInfoList(std::string driverId);
};

#endif // !_SAMPLE_SERVICE_

