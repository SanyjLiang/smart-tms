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
#ifndef _LMZ_DATA_SELECT_SERVICE_
#define _LMZ_DATA_SELECT_SERVICE_

#include "domain/dto/lmz/SelectDataDTO.h"

class DataSelectService
{
public:
	// Query one page of the shipper name list of one enterprise.
	// Returns null when the enterprise does not exist.
	GetShipperNamePageDTO::Wrapper GetShipperNamePage(long long enterpriseId,
													 const std::string& keywords,
													 uint64_t pageIndex,
													 uint64_t pageSize);
};

#endif // !_LMZ_DATA_SELECT_SERVICE_