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
#ifndef _LMZ_SHIPPER_NAME_DO_
#define _LMZ_SHIPPER_NAME_DO_

#include "../DoInclude.h"

/**
 * Read model of the shipper name list.
 * fullName comes from t_oa_enterprise.enterprise_name, t_shipper has no
 * full name column of its own.
 */
class ShipperNameDO : public BaseDO
{
	MYSQL_SYNTHESIZE(int64_t, shipperId, ShipperId);
	MYSQL_SYNTHESIZE(string, shortName, ShortName);
	MYSQL_SYNTHESIZE(string, fullName, FullName);

public:
	ShipperNameDO() : BaseDO("t_shipper") {}
};

typedef std::shared_ptr<ShipperNameDO> PtrShipperNameDO;

#endif // !_LMZ_SHIPPER_NAME_DO_