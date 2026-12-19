#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lmz
 @Date: 2026/12/07 10:00:00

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
#ifndef _LMZ_LOADING_UNLOADING_DO_
#define _LMZ_LOADING_UNLOADING_DO_

#include "../DoInclude.h"

/**
 * Read model of one loading/unloading record (t_waybill_path).
 */
class LoadingUnloadingDO : public BaseDO
{
	MYSQL_SYNTHESIZE(int64_t, pathId, PathId);
	MYSQL_SYNTHESIZE(int, type, Type);
	MYSQL_SYNTHESIZE(string, address, Address);
	MYSQL_SYNTHESIZE(string, contactName, ContactName);
	MYSQL_SYNTHESIZE(string, contactPhone, ContactPhone);
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
	LoadingUnloadingDO() : BaseDO("t_waybill_path") {}
};

typedef std::shared_ptr<LoadingUnloadingDO> PtrLoadingUnloadingDO;

#endif // !_LMZ_LOADING_UNLOADING_DO_