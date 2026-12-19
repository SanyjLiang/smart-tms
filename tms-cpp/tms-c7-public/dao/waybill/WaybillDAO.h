#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/12/02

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

#include "BaseDAO.h"
#include "domain/do/waybill/WaybillDO.h"
#include <optional>

struct WaybillCargoData
{
    std::uint64_t waybillId;
    std::int32_t type;
    std::string operateTime;
    std::optional<std::string> location, longitude, latitude, attachment;
    std::optional<std::string> sceneAttachment, poundListAttachment, poundListQuantity, adcode;
};

struct WaybillDetailData
{
    PtrWaybillDO waybill;
    std::optional<std::string> driverName, vehicleNumber;
};

// 装卸货凭证回显快照
struct WaybillVoucherSnapshot
{
    std::optional<std::string> location, longitude, latitude;
    std::optional<std::string> attachment, sceneAttachment, poundListAttachment;
};

class WaybillDAO : public BaseDAO
{
public:
    PtrWaybillDO lockWaybill(std::uint64_t enterpriseId, std::uint64_t waybillId);
    std::optional<WaybillDetailData> selectDetail(std::uint64_t enterpriseId, std::uint64_t waybillId);
    std::optional<WaybillVoucherSnapshot> selectVoucher(std::uint64_t voucherId);
    std::optional<std::uint64_t> selectVoucherId(std::uint64_t waybillId, std::int32_t type);
    std::uint64_t allocateVoucherId();
    void insertVoucher(std::uint64_t voucherId, const WaybillCargoData& data,
        std::uint64_t operatorId, const std::string& operatorName,
        std::int32_t userType, const std::string& userTypeDesc);
    void updateVoucher(std::uint64_t voucherId, const WaybillCargoData& data);
    void updateCargo(std::uint64_t enterpriseId, const WaybillCargoData& data);
    void updateSeal(std::uint64_t enterpriseId, std::uint64_t waybillId,
        const std::string& seal, const std::string& updateTime);
};
