/*
 Copyright Zero One Star. All rights reserved.

 @Author: juanbai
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
#include "DriverBankInfoController.h"
#include "service/DriverBankInfoService.h"

BankCardOptionVO::Wrapper DriverBankInfoController::execQueryDriverBankInfos(const DriverBankInfoQuery::Wrapper& query, const PayloadDTO& payload) {
	const std::string& driverId = (payload.getUserType() == 2) ? payload.getId() : std::to_string(query->driverId.getValue(0));

	// 没有查询到数据
	auto jvo = BankCardOptionVO::createShared();
	if (driverId.empty()) {
		jvo->init(oatpp::List<DriverBankInfoListDTO::Wrapper>::createShared(),		// 如果传入空值返回 40001
			ResultStatus(u8"平台端必须指定司机", 40001));
		return jvo;
	}

	// 查询数据
	auto result = DriverBankInfoService().getDriverBankInfoList(driverId);


	// 响应结果
	jvo->success(result);		// 调用 VO 展示结果
	return jvo;
}
