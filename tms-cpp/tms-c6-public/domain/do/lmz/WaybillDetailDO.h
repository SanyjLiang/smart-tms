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
#ifndef _LMZ_WAYBILL_DETAIL_DO_
#define _LMZ_WAYBILL_DETAIL_DO_

#include "../DoInclude.h"

/**
 * Read model of the waybill detail view.
 * It is assembled from t_waybill and its related tables, so no column
 * registration is needed here: the fields are filled by WaybillDetailMapper.
 */
class WaybillDetailDO : public BaseDO
{
	MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
	MYSQL_SYNTHESIZE(int64_t, orderId, OrderId);
	MYSQL_SYNTHESIZE(string, shipperName, ShipperName);
	MYSQL_SYNTHESIZE(string, businessTime, BusinessTime);
	MYSQL_SYNTHESIZE(int, settleMode, SettleMode);
	MYSQL_SYNTHESIZE(int, settleType, SettleType);
	MYSQL_SYNTHESIZE(string, driverName, DriverName);
	MYSQL_SYNTHESIZE(string, vehicleNo, VehicleNo);
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	MYSQL_SYNTHESIZE(int, waybillStatus, WaybillStatus);
	MYSQL_SYNTHESIZE(string, loadingPlace, LoadingPlace);
	MYSQL_SYNTHESIZE(string, unloadingPlace, UnloadingPlace);
	MYSQL_SYNTHESIZE(double, waybillAmount, WaybillAmount);
	MYSQL_SYNTHESIZE(string, createUser, CreateUser);
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
	WaybillDetailDO() : BaseDO("t_waybill") {}
};

typedef std::shared_ptr<WaybillDetailDO> PtrWaybillDetailDO;

#endif // !_LMZ_WAYBILL_DETAIL_DO_