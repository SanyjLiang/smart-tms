#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: George_wang
 @Date: 2026/12/01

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
#ifndef C4_COMMON_WAYBILL_LOAD_SERVICE_H
#define C4_COMMON_WAYBILL_LOAD_SERVICE_H

#include <cstdint>
#include <string>

/**
 * Input of "modify loading / unloading".
 * A plain struct keeps the service layer free of oatpp types.
 */
struct WaybillLoadInput
{
	std::int64_t waybillId = 0;
	int type = 0;				// 1 loading, 2 unloading
	std::string attachment;		// voucher image
	std::string sceneAttachment;
	std::string poundListAttachment;
	std::string location;
	double longitude = 0.0;
	double latitude = 0.0;
	bool hasLocation = false;
	double poundQuantity = 0.0;
	bool hasPoundQuantity = false;
};

/**
 * Business logic of "modify loading / unloading".
 */
class WaybillLoadService
{
public:
	/**
	 * Save one loading / unloading voucher and touch the waybill.
	 *
	 * Business rules, same as the reference system:
	 *   1. the waybill must exist and must not be cancelled;
	 *   2. one waybill can only have one voucher of each type;
	 *   3. voucher insert and waybill update are done in one transaction.
	 *
	 * @return empty string on success, otherwise the error message
	 */
	static std::string modify(const WaybillLoadInput& input);
};

#endif // !C4_COMMON_WAYBILL_LOAD_SERVICE_H
