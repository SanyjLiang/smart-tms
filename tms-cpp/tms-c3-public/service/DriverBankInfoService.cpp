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
#include "service/DriverBankInfoService.h"
#include "domain/dto/data_selection/DriverBankInfoDTO.h"
#include "dao/DriverBankInfoDAO.h"
#include "domain/do/DriverBankDO.h"
//#include <list>
//#include "id/UuidFacade.h"
#include "SimpleDateTimeFormat.h"
#include "id/SnowFlake.h"

oatpp::List<DriverBankInfoListDTO::Wrapper> DriverBankInfoService::getDriverBankInfoList(std::string driverId)
{
	// 查询数据
	DriverBankInfoDAO dao;
	auto res = dao.selectByDriverId(driverId);



	// 查询到数据转换成DTO
	auto list = oatpp::List<DriverBankInfoListDTO::Wrapper>::createShared();
	for (auto& i : res) {
		auto dto = DriverBankInfoListDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, i, bankId, BankId, bankName, BankName);		// DTO对象 <-- DO对象

		list->push_back(dto);
	}
	return list;
}
