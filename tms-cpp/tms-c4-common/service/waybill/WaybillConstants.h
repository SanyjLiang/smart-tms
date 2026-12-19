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
#ifndef C4_COMMON_WAYBILL_CONSTANTS_H
#define C4_COMMON_WAYBILL_CONSTANTS_H

/**
 * Shared business constants of the waybill module.
 * The values come from the reference system (SmartTMS) enumerations.
 */
namespace WaybillConst
{
	// t_waybill.waybill_status: 50 means the waybill is cancelled
	constexpr int kStatusCancelled = 50;

	// t_waybill_voucher.type: 1 loading, 2 unloading
	constexpr int kVoucherTypeLoading = 1;
	constexpr int kVoucherTypeUnloading = 2;

	// t_order.business_type_code: 1002998 means container transport
	constexpr int kBusinessTypeContainerTransport = 1002998;
}

#endif // !C4_COMMON_WAYBILL_CONSTANTS_H
