#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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
#ifndef _LMZ_WAYBILL_SERVICE_
#define _LMZ_WAYBILL_SERVICE_

#include "domain/dto/lmz/WaybillDTO.h"

class WayBillService
{
public:
	// Query one waybill detail by waybill id, null means not exists
	GetWaybillDetailDTO::Wrapper GetWaybillDetail(long long waybillId);
	// Query the loading/unloading records of one waybill, null means not exists
	oatpp::List<GetLoadingUnloadingListDTO::Wrapper> GetLoadingUnloading(long long waybillId);
};

#endif // !_LMZ_WAYBILL_SERVICE_